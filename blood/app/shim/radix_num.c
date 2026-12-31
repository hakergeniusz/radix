#define _GNU_SOURCE
// Arbitrary-precision numeric core for the Radix Blood port.
// Mirrors crates/radix-engine/src/{num,ops,format}.rs using GMP rationals
// (exact state), MPFR 200-bit floats (approx state) and recursive complex
// pairs. Values are immutable opaque handles (never freed during the run).
#include <gmp.h>
#include <mpfr.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WORK_P 200
#define GUARD_P 32
#define RM MPFR_RNDN
#define MAX_INT_OP 1000000
#define MAX_FACTORIAL 50000

typedef enum { RK_EXACT, RK_APPROX, RK_COMPLEX, RK_TEXT } RKind;

typedef struct RVal RVal;
struct RVal {
    RKind kind;
    mpq_t q;
    mpfr_t f;
    RVal *re;
    RVal *im;
    char *text;
};

static RVal **g_vals = NULL;
static int64_t g_n = 0, g_cap = 0;
static int32_t g_err = 0;

static void set_err(int32_t e) { g_err = e; }
int32_t blood_radix_num_last_error(void) { return g_err; }

static int64_t reg(RVal *v) {
    if (g_n == g_cap) {
        int64_t nc = g_cap ? g_cap * 2 : 256;
        RVal **nv = (RVal **)realloc(g_vals, (size_t)nc * sizeof(RVal *));
        if (!nv) abort();
        g_vals = nv;
        g_cap = nc;
    }
    g_vals[g_n] = v;
    g_n++;
    return g_n; // handle = index + 1
}

static RVal *ptr(int64_t h) {
    if (h <= 0 || h > g_n) return NULL;
    return g_vals[h - 1];
}

static RVal *alloc_val(RKind k) {
    RVal *v = (RVal *)calloc(1, sizeof(RVal));
    if (!v) abort();
    v->kind = k;
    return v;
}

static RVal *make_exact_q(const mpq_t q) {
    RVal *v = alloc_val(RK_EXACT);
    mpq_init(v->q);
    mpq_set(v->q, q);
    mpq_canonicalize(v->q);
    return v;
}

static RVal *make_exact_z(const mpz_t z) {
    RVal *v = alloc_val(RK_EXACT);
    mpq_init(v->q);
    mpq_set_z(v->q, z);
    return v;
}

static RVal *make_exact_si(long n) {
    RVal *v = alloc_val(RK_EXACT);
    mpq_init(v->q);
    mpq_set_si(v->q, n, 1);
    return v;
}

static RVal *make_approx_prec(const mpfr_t f, mpfr_prec_t p) {
    RVal *v = alloc_val(RK_APPROX);
    mpfr_init2(v->f, p);
    mpfr_set(v->f, f, RM);
    return v;
}

static RVal *make_approx_fresh(mpfr_prec_t p) {
    RVal *v = alloc_val(RK_APPROX);
    mpfr_init2(v->f, p);
    mpfr_set_zero(v->f, 1);
    return v;
}

static RVal *make_text(const char *s) {
    RVal *v = alloc_val(RK_TEXT);
    size_t n = strlen(s);
    v->text = (char *)malloc(n + 1);
    if (!v->text) abort();
    memcpy(v->text, s, n + 1);
    return v;
}

static RVal *make_complex(RVal *re, RVal *im);

static int is_zero_v(const RVal *v) {
    switch (v->kind) {
        case RK_EXACT: return mpq_sgn(v->q) == 0;
        case RK_APPROX: return mpfr_zero_p(v->f) != 0;
        default: return 0;
    }
}

static int is_negative_v(const RVal *v) {
    switch (v->kind) {
        case RK_EXACT: return mpq_sgn(v->q) < 0;
        case RK_APPROX: return mpfr_signbit(v->f) && !mpfr_zero_p(v->f);
        default: return 0;
    }
}

// to_ratio for a real value; returns 1 on success.
static int to_ratio(const RVal *v, mpq_t out) {
    if (!v) return 0;
    if (v->kind == RK_EXACT) {
        mpq_set(out, v->q);
        return 1;
    }
    if (v->kind == RK_APPROX) {
        if (mpfr_zero_p(v->f)) {
            mpq_set_si(out, 0, 1);
            return 1;
        }
        mpz_t m;
        mpz_init(m);
        mpfr_exp_t e = mpfr_get_z_2exp(m, v->f);
        if (e >= 0) {
            mpz_mul_2exp(m, m, (mp_bitcnt_t)e);
            mpq_set_z(out, m);
        } else {
            mpz_t den;
            mpz_init(den);
            mpz_set_ui(den, 1);
            mpz_mul_2exp(den, den, (mp_bitcnt_t)(-e));
            mpq_set_num(out, m);
            mpq_set_den(out, den);
            mpz_clear(den);
        }
        mpq_canonicalize(out);
        mpz_clear(m);
        return 1;
    }
    return 0;
}

// Convert real value to mpfr at precision p.
static int to_mpfr(const RVal *v, mpfr_t out, mpfr_prec_t p) {
    if (!v || (v->kind != RK_EXACT && v->kind != RK_APPROX)) return 0;
    if (v->kind == RK_APPROX) {
        if (mpfr_get_prec(v->f) == p) {
            mpfr_set(out, v->f, RM);
            return 1;
        }
        mpfr_set(out, v->f, RM);
        return 1;
    }
    mpq_t q;
    mpq_init(q);
    mpq_set(q, v->q);
    mpfr_set_q(out, q, RM);
    mpq_clear(q);
    return 1;
}

// as_integral: returns 1 and fills z when the value is exactly integral.
static int as_integral(const RVal *v, mpz_t z) {
    if (!v) return 0;
    if (v->kind == RK_EXACT) {
        if (!mpz_divisible_p(mpq_denref(v->q), mpq_numref(v->q)) &&
            mpq_denref(v->q)[0]._mp_size != 1) {
            // fallthrough to generic check below
        }
        if (mpz_cmp_ui(mpq_denref(v->q), 1) != 0) return 0;
        mpz_set(z, mpq_numref(v->q));
        return 1;
    }
    if (v->kind == RK_APPROX) {
        if (!mpfr_number_p(v->f)) return 0;
        if (mpfr_zero_p(v->f)) {
            mpz_set_ui(z, 0);
            return 1;
        }
        if (!mpfr_integer_p(v->f)) return 0;
        mpfr_get_z(z, v->f, MPFR_RNDZ);
        return 1;
    }
    return 0;
}

static RVal *make_complex(RVal *re, RVal *im) {
    if (is_zero_v(im)) return re;
    RVal *v = alloc_val(RK_COMPLEX);
    v->re = re;
    v->im = im;
    return v;
}

// Clone a value (shares immutable exact/approx handles by reusing them).
static RVal *vclone(RVal *v) { return v; }

// ---------------------------------------------------------------------------
// constructors exposed to Blood
// ---------------------------------------------------------------------------

static int valid_digits(const char *s, int radix) {
    for (const char *p = s; *p; p++) {
        char c = *p;
        int d;
        if (c >= '0' && c <= '9') d = c - '0';
        else if (c >= 'a' && c <= 'f') d = 10 + (c - 'a');
        else if (c >= 'A' && c <= 'F') d = 10 + (c - 'A');
        else return 0;
        if (d >= radix) return 0;
    }
    return 1;
}

int64_t blood_radix_num_new_dec(const char *text, int32_t radix) {
    set_err(0);
    if (!text || radix < 2 || radix > 16) { set_err(1); return 0; }
    const char *s = text;
    int neg = 0;
    if (*s == '-') { neg = 1; s++; }
    else if ((unsigned char)s[0] == 0xE2 && (unsigned char)s[1] == 0x88 && (unsigned char)s[2] == 0x92) { neg = 1; s += 3; }
    char ibuf[4096], fbuf[4096];
    size_t il = 0, fl = 0;
    while (*s && *s != '.') {
        if (il >= sizeof(ibuf) - 1) { set_err(1); return 0; }
        ibuf[il++] = *s++;
    }
    ibuf[il] = 0;
    if (*s == '.') {
        s++;
        while (*s) {
            if (fl >= sizeof(fbuf) - 1) { set_err(1); return 0; }
            fbuf[fl++] = *s++;
        }
    }
    fbuf[fl] = 0;
    if (il == 0 && fl == 0) { set_err(1); return 0; }
    if ((il && !valid_digits(ibuf, radix)) || (fl && !valid_digits(fbuf, radix))) {
        set_err(1);
        return 0;
    }
    mpz_t ip, fp, den;
    mpz_init(ip); mpz_init(fp); mpz_init(den);
    if (il) mpz_set_str(ip, ibuf, radix); else mpz_set_ui(ip, 0);
    if (fl) mpz_set_str(fp, fbuf, radix); else mpz_set_ui(fp, 0);
    mpz_ui_pow_ui(den, (unsigned long)radix, (unsigned long)fl);
    // value = ip + fp/den = (ip*den + fp)/den
    mpz_mul(ip, ip, den);
    mpz_add(ip, ip, fp);
    if (neg) mpz_neg(ip, ip);
    RVal *v = alloc_val(RK_EXACT);
    mpq_init(v->q);
    mpq_set_num(v->q, ip);
    mpq_set_den(v->q, den);
    mpq_canonicalize(v->q);
    mpz_clear(ip); mpz_clear(fp); mpz_clear(den);
    return reg(v);
}

int64_t blood_radix_num_new_int(const char *dec) {
    set_err(0);
    if (!dec) { set_err(1); return 0; }
    mpz_t z;
    mpz_init(z);
    if (mpz_set_str(z, dec, 10) != 0) { mpz_clear(z); set_err(1); return 0; }
    RVal *v = make_exact_z(z);
    mpz_clear(z);
    return reg(v);
}

// Exact rational from decimal scientific literal "d.dddde-xx" (constants).
static RVal *exact_from_decimal(const char *s) {
    const char *e = strchr(s, 'e');
    if (!e) e = strchr(s, 'E');
    int exp = 0;
    char mant[128];
    if (e) {
        size_t n = (size_t)(e - s);
        if (n >= sizeof(mant)) n = sizeof(mant) - 1;
        memcpy(mant, s, n);
        mant[n] = 0;
        exp = atoi(e + 1);
    } else {
        snprintf(mant, sizeof(mant), "%s", s);
    }
    int neg = 0;
    const char *m = mant;
    if (*m == '-') { neg = 1; m++; }
    else if (*m == '+') m++;
    char digits[256];
    size_t dl = 0;
    int frac = 0, seen_dot = 0;
    for (; *m; m++) {
        if (*m == '.') { seen_dot = 1; continue; }
        digits[dl++] = *m;
        if (seen_dot) frac++;
    }
    digits[dl] = 0;
    mpz_t num, den;
    mpz_init(num); mpz_init(den);
    if (dl) mpz_set_str(num, digits, 10); else mpz_set_ui(num, 0);
    if (neg) mpz_neg(num, num);
    long shift = (long)exp - (long)frac;
    if (shift > 10000) shift = 10000;
    if (shift < -10000) shift = -10000;
    if (shift >= 0) {
        mpz_ui_pow_ui(den, 10, (unsigned long)shift);
        mpz_mul(num, num, den);
        mpz_set_ui(den, 1);
    } else {
        mpz_ui_pow_ui(den, 10, (unsigned long)(-shift));
    }
    RVal *v = alloc_val(RK_EXACT);
    mpq_init(v->q);
    mpq_set_num(v->q, num);
    mpq_set_den(v->q, den);
    mpq_canonicalize(v->q);
    mpz_clear(num); mpz_clear(den);
    return v;
}

static RVal *mpfr_pi_val(mpfr_prec_t p) {
    RVal *v = make_approx_fresh(p);
    mpfr_const_pi(v->f, RM);
    return v;
}

static RVal *mpfr_e_val(mpfr_prec_t p) {
    RVal *v = make_approx_fresh(p);
    mpfr_set_ui(v->f, 1, RM);
    mpfr_exp(v->f, v->f, RM);
    return v;
}

int64_t blood_radix_num_const(const char *key) {
    set_err(0);
    if (!key) { set_err(7); return 0; }
    RVal *v = NULL;
    if (!strcmp(key, "pi")) v = mpfr_pi_val(WORK_P);
    else if (!strcmp(key, "e")) v = mpfr_e_val(WORK_P);
    else if (!strcmp(key, "tau")) {
        RVal *p = mpfr_pi_val(WORK_P);
        v = make_approx_fresh(WORK_P);
        mpfr_mul_ui(v->f, p->f, 2, RM);
    } else if (!strcmp(key, "i")) {
        RVal *z = make_exact_si(0);
        RVal *o = make_exact_si(1);
        v = make_complex(z, o);
    } else if (!strcmp(key, "phi")) {
        RVal *five = make_exact_si(5);
        // (1 + sqrt(5))/2 -> via exported op below
        extern int64_t blood_radix_num_sqrt(int64_t);
        extern int64_t blood_radix_num_add(int64_t, int64_t);
        extern int64_t blood_radix_num_div(int64_t, int64_t);
        RVal *s = ptr(blood_radix_num_sqrt(reg(five)));
        RVal *one = make_exact_si(1);
        RVal *sum = ptr(blood_radix_num_add(reg(s), reg(one)));
        RVal *two = make_exact_si(2);
        v = ptr(blood_radix_num_div(reg(sum), reg(two)));
        return reg(vclone(v));
    } else if (!strcmp(key, "alpha")) v = exact_from_decimal("7.2973525643e-3");
    else if (!strcmp(key, "sigma")) v = exact_from_decimal("5.670374419e-8");
    else if (!strcmp(key, "me")) v = exact_from_decimal("9.1093837139e-31");
    else if (!strcmp(key, "mp")) v = exact_from_decimal("1.67262192595e-27");
    else if (!strcmp(key, "mu")) v = exact_from_decimal("1.66053906892e-27");
    else if (!strcmp(key, "mu0")) v = exact_from_decimal("1.25663706127e-6");
    else if (!strcmp(key, "eps0")) v = exact_from_decimal("8.8541878128e-12");
    else if (!strcmp(key, "z0")) v = exact_from_decimal("376.730313412");
    else if (!strcmp(key, "h")) v = exact_from_decimal("6.62607015e-34");
    else if (!strcmp(key, "k")) v = exact_from_decimal("1.380649e-23");
    else if (!strcmp(key, "R")) v = exact_from_decimal("8.31446261815324");
    else if (!strcmp(key, "G")) v = exact_from_decimal("6.67430e-11");
    else if (!strcmp(key, "g")) v = exact_from_decimal("9.80665");
    else if (!strcmp(key, "c") || !strcmp(key, "c0")) v = exact_from_decimal("299792458");
    else if (!strcmp(key, "q")) v = exact_from_decimal("1.602176634e-19");
    else if (!strcmp(key, "NA") || !strcmp(key, "na")) v = exact_from_decimal("6.02214076e23");
    else { set_err(7); return 0; }
    return reg(v);
}

int32_t blood_radix_num_kind(int64_t h) {
    RVal *v = ptr(h);
    return v ? (int32_t)v->kind : -1;
}
int32_t blood_radix_num_is_exact(int64_t h) {
    RVal *v = ptr(h);
    return (v && v->kind == RK_EXACT) ? 1 : 0;
}
int32_t blood_radix_num_is_zero(int64_t h) {
    RVal *v = ptr(h);
    return (v && is_zero_v(v)) ? 1 : 0;
}
int32_t blood_radix_num_is_negative(int64_t h) {
    RVal *v = ptr(h);
    return (v && is_negative_v(v)) ? 1 : 0;
}
int32_t blood_radix_num_is_integral(int64_t h) {
    RVal *v = ptr(h);
    if (!v) return 0;
    mpz_t z;
    mpz_init(z);
    int ok = as_integral(v, z);
    mpz_clear(z);
    return ok;
}
int32_t blood_radix_num_is_odd_int(int64_t h) {
    RVal *v = ptr(h);
    if (!v) return 0;
    mpz_t z;
    mpz_init(z);
    int ok = as_integral(v, z);
    int odd = ok && mpz_odd_p(z);
    mpz_clear(z);
    return odd;
}
int32_t blood_radix_num_is_complex(int64_t h) {
    RVal *v = ptr(h);
    return (v && v->kind == RK_COMPLEX) ? 1 : 0;
}
int64_t blood_radix_num_to_int_str(int64_t h, uint8_t *out, size_t cap) {
    RVal *v = ptr(h);
    if (!v || !out || cap == 0) return -1;
    mpz_t z;
    mpz_init(z);
    if (!as_integral(v, z)) { mpz_clear(z); return -1; }
    char *s = mpz_get_str(NULL, 10, z);
    size_t n = strlen(s);
    if (n >= cap) { free(s); mpz_clear(z); return -1; }
    memcpy(out, s, n);
    free(s);
    mpz_clear(z);
    return (int64_t)n;
}

// Decimal text of a real value as f64 (for conversion-mode bridge).
int64_t blood_radix_num_to_double_str(int64_t h, uint8_t *out, size_t cap) {
    RVal *v = ptr(h);
    if (!v || !out || cap == 0) return -1;
    if (v->kind == RK_COMPLEX || v->kind == RK_TEXT) return -1;
    mpq_t q;
    mpq_init(q);
    to_ratio(v, q);
    double d = mpq_get_d(q);
    mpq_clear(q);
    char buf[64];
    int n = snprintf(buf, sizeof(buf), "%.17g", d);
    if (n < 0 || (size_t)n >= cap) return -1;
    memcpy(out, buf, (size_t)n);
    return (int64_t)n;
}

int32_t blood_radix_num_cmp(int64_t ha, int64_t hb) {
    set_err(0);
    RVal *a = ptr(ha), *b = ptr(hb);
    if (!a || !b) { set_err(7); return 0; }
    mpq_t qa, qb;
    mpq_init(qa); mpq_init(qb);
    if (!to_ratio(a, qa) || !to_ratio(b, qb)) {
        mpq_clear(qa); mpq_clear(qb);
        set_err(7);
        return 0;
    }
    int c = mpq_cmp(qa, qb);
    mpq_clear(qa); mpq_clear(qb);
    return c < 0 ? -1 : (c > 0 ? 1 : 0);
}

int64_t blood_radix_num_to_approx(int64_t h) {
    RVal *v = ptr(h);
    if (!v) return 0;
    if (v->kind == RK_APPROX || v->kind == RK_COMPLEX) return h;
    if (v->kind != RK_EXACT) { set_err(7); return 0; }
    RVal *r = make_approx_fresh(WORK_P);
    mpq_t q;
    mpq_init(q);
    mpq_set(q, v->q);
    mpfr_set_q(r->f, q, RM);
    mpq_clear(q);
    return reg(r);
}

// ---------------------------------------------------------------------------
// real/complex arithmetic
// ---------------------------------------------------------------------------

int64_t blood_radix_num_neg(int64_t h);

// exact rational +,-,*,/ with promotion to 200-bit approx
static RVal *arith(RVal *a, RVal *b, int op) {
    if (a->kind == RK_EXACT && b->kind == RK_EXACT) {
        RVal *r = alloc_val(RK_EXACT);
        mpq_init(r->q);
        switch (op) {
            case 0: mpq_add(r->q, a->q, b->q); break;
            case 1: mpq_sub(r->q, a->q, b->q); break;
            case 2: mpq_mul(r->q, a->q, b->q); break;
            case 3:
                if (mpq_sgn(b->q) == 0) { set_err(2); return NULL; }
                mpq_div(r->q, a->q, b->q);
                break;
        }
        mpq_canonicalize(r->q);
        return r;
    }
    if (a->kind == RK_TEXT || b->kind == RK_TEXT) { set_err(7); return NULL; }
    RVal *r = make_approx_fresh(WORK_P);
    mpfr_t x, y;
    mpfr_init2(x, WORK_P);
    mpfr_init2(y, WORK_P);
    if (!to_mpfr(a, x, WORK_P) || !to_mpfr(b, y, WORK_P)) {
        mpfr_clear(x); mpfr_clear(y);
        set_err(7);
        return NULL;
    }
    switch (op) {
        case 0: mpfr_add(r->f, x, y, RM); break;
        case 1: mpfr_sub(r->f, x, y, RM); break;
        case 2: mpfr_mul(r->f, x, y, RM); break;
        case 3:
            if (mpfr_zero_p(y)) { mpfr_clear(x); mpfr_clear(y); set_err(2); return NULL; }
            mpfr_div(r->f, x, y, RM);
            break;
    }
    mpfr_clear(x); mpfr_clear(y);
    return r;
}

static int has_complex(RVal *a) { return a->kind == RK_COMPLEX; }

static RVal *v_add(RVal *a, RVal *b);
static RVal *v_sub(RVal *a, RVal *b);
static RVal *v_mul(RVal *a, RVal *b);
static RVal *v_div(RVal *a, RVal *b);
static RVal *v_neg(RVal *a);

static RVal *v_neg(RVal *a) {
    if (a->kind == RK_EXACT) {
        mpq_t q; mpq_init(q);
        mpq_neg(q, a->q);
        RVal *r = make_exact_q(q);
        mpq_clear(q);
        return r;
    }
    if (a->kind == RK_APPROX) {
        RVal *r = make_approx_fresh(mpfr_get_prec(a->f));
        mpfr_neg(r->f, a->f, RM);
        return r;
    }
    if (a->kind == RK_COMPLEX) {
        RVal *re = v_neg(a->re);
        RVal *im = v_neg(a->im);
        return make_complex(re, im);
    }
    set_err(7);
    return NULL;
}

static void split_complex(RVal *v, RVal **re, RVal **im) {
    if (v->kind == RK_COMPLEX) { *re = v->re; *im = v->im; }
    else { *re = v; *im = NULL; }
}

static RVal *v_add(RVal *a, RVal *b) {
    if (has_complex(a) || has_complex(b)) {
        RVal *a1, *a2, *b1, *b2;
        split_complex(a, &a1, &a2);
        split_complex(b, &b1, &b2);
        RVal *re = v_add(a1, b1);
        if (!re) return NULL;
        RVal *im;
        if (!a2 && !b2) im = make_exact_si(0);
        else if (!a2) im = vclone(b2);
        else if (!b2) im = vclone(a2);
        else { im = v_add(a2, b2); if (!im) return NULL; }
        return make_complex(re, im);
    }
    return arith(a, b, 0);
}

static RVal *v_sub(RVal *a, RVal *b) {
    if (has_complex(a) || has_complex(b)) {
        RVal *a1, *a2, *b1, *b2;
        split_complex(a, &a1, &a2);
        split_complex(b, &b1, &b2);
        RVal *re = v_sub(a1, b1);
        if (!re) return NULL;
        RVal *im;
        if (!a2 && !b2) im = make_exact_si(0);
        else if (!a2) { im = v_neg(b2); if (!im) return NULL; }
        else if (!b2) im = vclone(a2);
        else { im = v_sub(a2, b2); if (!im) return NULL; }
        return make_complex(re, im);
    }
    return arith(a, b, 1);
}

static RVal *v_mul(RVal *a, RVal *b) {
    if (has_complex(a) || has_complex(b)) {
        RVal *a1, *a2, *b1, *b2;
        split_complex(a, &a1, &a2);
        split_complex(b, &b1, &b2);
        if (a2 && b2) {
            RVal *ac = v_mul(a1, b1); if (!ac) return NULL;
            RVal *bd = v_mul(a2, b2); if (!bd) return NULL;
            RVal *ad = v_mul(a1, b2); if (!ad) return NULL;
            RVal *bc = v_mul(a2, b1); if (!bc) return NULL;
            RVal *re = v_sub(ac, bd); if (!re) return NULL;
            RVal *im = v_add(ad, bc); if (!im) return NULL;
            return make_complex(re, im);
        } else if (a2) {
            RVal *re = v_mul(a1, b); if (!re) return NULL;
            RVal *im = v_mul(a2, b); if (!im) return NULL;
            return make_complex(re, im);
        } else {
            RVal *re = v_mul(a, b1); if (!re) return NULL;
            RVal *im = v_mul(a, b2); if (!im) return NULL;
            return make_complex(re, im);
        }
    }
    return arith(a, b, 2);
}

static RVal *v_div(RVal *a, RVal *b) {
    if (is_zero_v(b)) { set_err(2); return NULL; }
    if (has_complex(a) || has_complex(b)) {
        RVal *a1, *a2, *b1, *b2;
        split_complex(a, &a1, &a2);
        split_complex(b, &b1, &b2);
        if (a2 && b2) {
            RVal *ac = v_mul(a1, b1); if (!ac) return NULL;
            RVal *bd = v_mul(a2, b2); if (!bd) return NULL;
            RVal *bc = v_mul(a2, b1); if (!bc) return NULL;
            RVal *ad = v_mul(a1, b2); if (!ad) return NULL;
            RVal *b1sq = v_mul(b1, b1); if (!b1sq) return NULL;
            RVal *b2sq = v_mul(b2, b2); if (!b2sq) return NULL;
            RVal *den = v_add(b1sq, b2sq); if (!den) return NULL;
            RVal *num_re = v_add(ac, bd); if (!num_re) return NULL;
            RVal *num_im = v_sub(bc, ad); if (!num_im) return NULL;
            RVal *re = v_div(num_re, den); if (!re) return NULL;
            RVal *im = v_div(num_im, den); if (!im) return NULL;
            return make_complex(re, im);
        } else if (a2) {
            RVal *re = v_div(a1, b); if (!re) return NULL;
            RVal *im = v_div(a2, b); if (!im) return NULL;
            return make_complex(re, im);
        } else {
            RVal *b1sq = v_mul(b1, b1); if (!b1sq) return NULL;
            RVal *b2sq = v_mul(b2, b2); if (!b2sq) return NULL;
            RVal *den = v_add(b1sq, b2sq); if (!den) return NULL;
            RVal *ab1 = v_mul(a, b1); if (!ab1) return NULL;
            RVal *ab2 = v_mul(a, b2); if (!ab2) return NULL;
            RVal *re = v_div(ab1, den); if (!re) return NULL;
            RVal *nab2 = v_neg(ab2); if (!nab2) return NULL;
            RVal *im = v_div(nab2, den); if (!im) return NULL;
            return make_complex(re, im);
        }
    }
    return arith(a, b, 3);
}

int64_t blood_radix_num_add(int64_t ha, int64_t hb) {
    set_err(0);
    RVal *r = v_add(ptr(ha), ptr(hb));
    return r ? reg(r) : 0;
}
int64_t blood_radix_num_sub(int64_t ha, int64_t hb) {
    set_err(0);
    RVal *r = v_sub(ptr(ha), ptr(hb));
    return r ? reg(r) : 0;
}
int64_t blood_radix_num_mul(int64_t ha, int64_t hb) {
    set_err(0);
    RVal *r = v_mul(ptr(ha), ptr(hb));
    return r ? reg(r) : 0;
}
int64_t blood_radix_num_div(int64_t ha, int64_t hb) {
    set_err(0);
    RVal *r = v_div(ptr(ha), ptr(hb));
    return r ? reg(r) : 0;
}

int64_t blood_radix_num_neg(int64_t h) {
    set_err(0);
    RVal *v = ptr(h);
    if (!v) { set_err(7); return 0; }
    if (v->kind == RK_EXACT) {
        mpq_t q;
        mpq_init(q);
        mpq_neg(q, v->q);
        RVal *r = make_exact_q(q);
        mpq_clear(q);
        return reg(r);
    }
    if (v->kind == RK_APPROX) {
        RVal *r = make_approx_fresh(mpfr_get_prec(v->f));
        mpfr_neg(r->f, v->f, RM);
        return reg(r);
    }
    if (v->kind == RK_COMPLEX) {
        RVal *re = ptr(blood_radix_num_neg(reg(vclone(v->re))));
        RVal *im = ptr(blood_radix_num_neg(reg(vclone(v->im))));
        if (!re || !im) return 0;
        return reg(make_complex(re, im));
    }
    set_err(7);
    return 0;
}

// ---------------------------------------------------------------------------
// transcendedentals (guard precision, rounded back to 200)
// ---------------------------------------------------------------------------

typedef enum { F_SIN, F_COS, F_TAN, F_ASIN, F_ACOS, F_ATAN, F_SINH, F_COSH, F_TANH, F_EXP, F_LN, F_SQRT } Fun;

static int mpfr_unary(Fun f, const RVal *v, mpfr_t out, mpfr_prec_t p) {
    mpfr_t x;
    mpfr_init2(x, p);
    if (!to_mpfr(v, x, p)) { mpfr_clear(x); return 0; }
    mpfr_prec_t gp = WORK_P + GUARD_P;
    mpfr_t gx;
    mpfr_init2(gx, gp);
    mpfr_set(gx, x, RM);
    mpfr_clear(x);
    switch (f) {
        case F_SIN: mpfr_sin(out, gx, RM); break;
        case F_COS: mpfr_cos(out, gx, RM); break;
        case F_TAN: mpfr_tan(out, gx, RM); break;
        case F_ASIN: mpfr_asin(out, gx, RM); break;
        case F_ACOS: mpfr_acos(out, gx, RM); break;
        case F_ATAN: mpfr_atan(out, gx, RM); break;
        case F_SINH: mpfr_sinh(out, gx, RM); break;
        case F_COSH: mpfr_cosh(out, gx, RM); break;
        case F_TANH: mpfr_tanh(out, gx, RM); break;
        case F_EXP: mpfr_exp(out, gx, RM); break;
        case F_LN: mpfr_log(out, gx, RM); break;
        case F_SQRT: mpfr_sqrt(out, gx, RM); break;
    }
    mpfr_clear(gx);
    return 1;
}

static int mpfr_known(mpfr_t v) { return mpfr_number_p(v) || mpfr_inf_p(v); }

// approximate real result from guard precision, rounded to WORK_P
static RVal *approx_from_guard(mpfr_t guard) {
    if (mpfr_nan_p(guard)) { set_err(7); return NULL; }
    RVal *r = make_approx_fresh(WORK_P);
    mpfr_set(r->f, guard, RM);
    return r;
}

static RVal *real_unary(Fun f, RVal *v) {
    if (v->kind == RK_TEXT || v->kind == RK_COMPLEX) { set_err(7); return NULL; }
    if (f == F_ASIN || f == F_ACOS) {
        mpq_t q; mpq_init(q);
        if (to_ratio(v, q)) {
            int neg = mpq_sgn(q) < 0;
            mpq_t a; mpq_init(a);
            mpq_abs(a, q);
            int gt = mpq_cmp_ui(a, 1, 1) > 0;
            mpq_clear(a); mpq_clear(q);
            if (gt) { set_err(7); return NULL; }
            (void)neg;
        } else { mpq_clear(q); set_err(7); return NULL; }
    }
    if (f == F_LN) {
        if (is_zero_v(v)) { set_err(7); return NULL; }
        if (is_negative_v(v)) {
            // ln|x| + i*pi
            RVal *pos = make_exact_si(0);
            RVal *absv = v_sub(pos, v);
            if (!absv) return NULL;
            mpfr_t out; mpfr_init2(out, WORK_P + GUARD_P);
            if (!mpfr_unary(F_LN, absv, out, WORK_P + GUARD_P)) { mpfr_clear(out); set_err(7); return NULL; }
            RVal *l = approx_from_guard(out); mpfr_clear(out);
            if (!l) return NULL;
            RVal *pi = mpfr_pi_val(WORK_P);
            return make_complex(l, pi);
        }
    }
    mpfr_t out; mpfr_init2(out, WORK_P + GUARD_P);
    if (!mpfr_unary(f, v, out, WORK_P + GUARD_P)) { mpfr_clear(out); set_err(7); return NULL; }
    RVal *r = approx_from_guard(out);
    mpfr_clear(out);
    return r;
}

// complex helpers mirroring ops.rs
static RVal *c_exp(RVal *re, RVal *im);
static RVal *c_ln(RVal *re, RVal *im);
static RVal *c_sqrt(RVal *re, RVal *im);
static RVal *c_sin(RVal *re, RVal *im);
static RVal *c_cos(RVal *re, RVal *im);
static RVal *c_tan(RVal *re, RVal *im);
static RVal *c_sinh(RVal *re, RVal *im);
static RVal *c_cosh(RVal *re, RVal *im);
static RVal *c_tanh(RVal *re, RVal *im);

static RVal *c_exp(RVal *re, RVal *im) {
    if (is_zero_v(im)) return real_unary(F_EXP, re);
    RVal *r = real_unary(F_EXP, re); if (!r) return NULL;
    RVal *c = real_unary(F_COS, im); if (!c) return NULL;
    RVal *s = real_unary(F_SIN, im); if (!s) return NULL;
    RVal *a = v_mul(r, c); if (!a) return NULL;
    RVal *b = v_mul(r, s); if (!b) return NULL;
    return make_complex(a, b);
}
static RVal *c_ln(RVal *re, RVal *im) {
    if (is_zero_v(re) && is_zero_v(im)) { set_err(7); return NULL; }
    if (is_zero_v(im) && !is_negative_v(re)) return real_unary(F_LN, re);
    RVal *re2 = v_mul(re, re); if (!re2) return NULL;
    RVal *im2 = v_mul(im, im); if (!im2) return NULL;
    RVal *sum = v_add(re2, im2); if (!sum) return NULL;
    extern int64_t blood_radix_num_sqrt(int64_t);
    RVal *mag = ptr(blood_radix_num_sqrt(reg(sum)));
    if (!mag) return NULL;
    RVal *lnr = real_unary(F_LN, mag); if (!lnr) return NULL;
    mpfr_t xr, xi, out;
    mpfr_init2(xr, WORK_P + GUARD_P);
    mpfr_init2(xi, WORK_P + GUARD_P);
    mpfr_init2(out, WORK_P + GUARD_P);
    if (!to_mpfr(re, xr, WORK_P + GUARD_P) || !to_mpfr(im, xi, WORK_P + GUARD_P)) {
        mpfr_clear(xr); mpfr_clear(xi); mpfr_clear(out); set_err(7); return NULL;
    }
    mpfr_atan2(out, xi, xr, RM);
    RVal *theta = approx_from_guard(out);
    mpfr_clear(xr); mpfr_clear(xi); mpfr_clear(out);
    if (!theta) return NULL;
    return make_complex(lnr, theta);
}
static RVal *c_sin(RVal *re, RVal *im) {
    RVal *sr = real_unary(F_SIN, re); if (!sr) return NULL;
    RVal *ch = real_unary(F_COSH, im); if (!ch) return NULL;
    RVal *cr = real_unary(F_COS, re); if (!cr) return NULL;
    RVal *sh = real_unary(F_SINH, im); if (!sh) return NULL;
    RVal *a = v_mul(sr, ch); if (!a) return NULL;
    RVal *b = v_mul(cr, sh); if (!b) return NULL;
    return make_complex(a, b);
}
static RVal *c_cos(RVal *re, RVal *im) {
    RVal *cr = real_unary(F_COS, re); if (!cr) return NULL;
    RVal *ch = real_unary(F_COSH, im); if (!ch) return NULL;
    RVal *sr = real_unary(F_SIN, re); if (!sr) return NULL;
    RVal *sh = real_unary(F_SINH, im); if (!sh) return NULL;
    RVal *a = v_mul(cr, ch); if (!a) return NULL;
    RVal *b = v_mul(sr, sh); if (!b) return NULL;
    RVal *z = make_exact_si(0);
    RVal *nb = v_sub(z, b); if (!nb) return NULL;
    return make_complex(a, nb);
}
static RVal *c_tan(RVal *re, RVal *im) {
    RVal *n = c_sin(re, im); if (!n) return NULL;
    RVal *d = c_cos(re, im); if (!d) return NULL;
    return v_div(n, d);
}
static RVal *c_sinh(RVal *re, RVal *im) {
    RVal *sh = real_unary(F_SINH, re); if (!sh) return NULL;
    RVal *cr = real_unary(F_COS, im); if (!cr) return NULL;
    RVal *ch = real_unary(F_COSH, re); if (!ch) return NULL;
    RVal *sr = real_unary(F_SIN, im); if (!sr) return NULL;
    RVal *a = v_mul(sh, cr); if (!a) return NULL;
    RVal *b = v_mul(ch, sr); if (!b) return NULL;
    return make_complex(a, b);
}
static RVal *c_cosh(RVal *re, RVal *im) {
    RVal *ch = real_unary(F_COSH, re); if (!ch) return NULL;
    RVal *cr = real_unary(F_COS, im); if (!cr) return NULL;
    RVal *sh = real_unary(F_SINH, re); if (!sh) return NULL;
    RVal *sr = real_unary(F_SIN, im); if (!sr) return NULL;
    RVal *a = v_mul(ch, cr); if (!a) return NULL;
    RVal *b = v_mul(sh, sr); if (!b) return NULL;
    return make_complex(a, b);
}
static RVal *c_tanh(RVal *re, RVal *im) {
    RVal *n = c_sinh(re, im); if (!n) return NULL;
    RVal *d = c_cosh(re, im); if (!d) return NULL;
    return v_div(n, d);
}
static RVal *c_sqrt(RVal *re, RVal *im) {
    RVal *a2 = v_mul(re, re); if (!a2) return NULL;
    RVal *b2 = v_mul(im, im); if (!b2) return NULL;
    RVal *sum = v_add(a2, b2); if (!sum) return NULL;
    extern int64_t blood_radix_num_sqrt(int64_t);
    RVal *r = ptr(blood_radix_num_sqrt(reg(sum))); if (!r) return NULL;
    RVal *two = make_exact_si(2);
    RVal *rp = v_add(r, re); if (!rp) return NULL;
    RVal *u0 = v_div(rp, two); if (!u0) return NULL;
    RVal *u = ptr(blood_radix_num_sqrt(reg(u0))); if (!u) return NULL;
    RVal *rm = v_sub(r, re); if (!rm) return NULL;
    RVal *v0 = v_div(rm, two); if (!v0) return NULL;
    RVal *vv = ptr(blood_radix_num_sqrt(reg(v0))); if (!vv) return NULL;
    RVal *v = vv;
    if (is_negative_v(im) && !is_zero_v(vv)) {
        RVal *neg = ptr(blood_radix_num_neg(reg(vclone(vv))));
        if (!neg) return NULL;
        v = neg;
    }
    return make_complex(u, v);
}

// dispatch complex-aware unary transcendental
int64_t blood_radix_num_sin(int64_t h) {
    set_err(0); RVal *v = ptr(h); if (!v) { set_err(7); return 0; }
    RVal *r = (v->kind == RK_COMPLEX) ? c_sin(v->re, v->im) : real_unary(F_SIN, v);
    return r ? reg(r) : 0;
}
int64_t blood_radix_num_cos(int64_t h) {
    set_err(0); RVal *v = ptr(h); if (!v) { set_err(7); return 0; }
    RVal *r = (v->kind == RK_COMPLEX) ? c_cos(v->re, v->im) : real_unary(F_COS, v);
    return r ? reg(r) : 0;
}
int64_t blood_radix_num_tan(int64_t h) {
    set_err(0); RVal *v = ptr(h); if (!v) { set_err(7); return 0; }
    RVal *r = (v->kind == RK_COMPLEX) ? c_tan(v->re, v->im) : real_unary(F_TAN, v);
    return r ? reg(r) : 0;
}
int64_t blood_radix_num_asin(int64_t h) {
    set_err(0); RVal *v = ptr(h); if (!v) { set_err(7); return 0; }
    RVal *r = real_unary(F_ASIN, v); return r ? reg(r) : 0;
}
int64_t blood_radix_num_acos(int64_t h) {
    set_err(0); RVal *v = ptr(h); if (!v) { set_err(7); return 0; }
    RVal *r = real_unary(F_ACOS, v); return r ? reg(r) : 0;
}
int64_t blood_radix_num_atan(int64_t h) {
    set_err(0); RVal *v = ptr(h); if (!v) { set_err(7); return 0; }
    RVal *r = real_unary(F_ATAN, v); return r ? reg(r) : 0;
}
int64_t blood_radix_num_sinh(int64_t h) {
    set_err(0); RVal *v = ptr(h); if (!v) { set_err(7); return 0; }
    RVal *r = (v->kind == RK_COMPLEX) ? c_sinh(v->re, v->im) : real_unary(F_SINH, v);
    return r ? reg(r) : 0;
}
int64_t blood_radix_num_cosh(int64_t h) {
    set_err(0); RVal *v = ptr(h); if (!v) { set_err(7); return 0; }
    RVal *r = (v->kind == RK_COMPLEX) ? c_cosh(v->re, v->im) : real_unary(F_COSH, v);
    return r ? reg(r) : 0;
}
int64_t blood_radix_num_tanh(int64_t h) {
    set_err(0); RVal *v = ptr(h); if (!v) { set_err(7); return 0; }
    RVal *r = (v->kind == RK_COMPLEX) ? c_tanh(v->re, v->im) : real_unary(F_TANH, v);
    return r ? reg(r) : 0;
}
int64_t blood_radix_num_exp(int64_t h) {
    set_err(0); RVal *v = ptr(h); if (!v) { set_err(7); return 0; }
    RVal *r = (v->kind == RK_COMPLEX) ? c_exp(v->re, v->im) : real_unary(F_EXP, v);
    return r ? reg(r) : 0;
}
int64_t blood_radix_num_ln(int64_t h) {
    set_err(0); RVal *v = ptr(h); if (!v) { set_err(7); return 0; }
    RVal *r = (v->kind == RK_COMPLEX) ? c_ln(v->re, v->im) : real_unary(F_LN, v);
    return r ? reg(r) : 0;
}

// exact/approx sqrt matching sqrt_v
int64_t blood_radix_num_sqrt(int64_t h) {
    set_err(0);
    RVal *v = ptr(h);
    if (!v) { set_err(7); return 0; }
    if (v->kind == RK_COMPLEX) {
        RVal *r = c_sqrt(v->re, v->im);
        return r ? reg(r) : 0;
    }
    if (v->kind == RK_TEXT) { set_err(7); return 0; }
    mpq_t q; mpq_init(q);
    if (!to_ratio(v, q)) { mpq_clear(q); set_err(7); return 0; }
    if (mpq_sgn(q) < 0) {
        // sqrt(-x) = sqrt(x) * i
        RVal *z = make_exact_si(0);
        RVal *absq = v_sub(z, v); // approx/exact positive x
        if (!absq) { mpq_clear(q); return 0; }
        RVal *sq = ptr(blood_radix_num_sqrt(reg(absq)));
        mpq_clear(q);
        if (!sq) return 0;
        RVal *i = ptr(blood_radix_num_const("i"));
        RVal *r = v_mul(sq, i);
        return r ? reg(r) : 0;
    }
    // exact perfect square check
    if (v->kind == RK_EXACT) {
        mpz_t n, d, sn, sd;
        mpz_init(n); mpz_init(d); mpz_init(sn); mpz_init(sd);
        mpz_set(n, mpq_numref(q));
        mpz_set(d, mpq_denref(q));
        mpz_abs(n, n);
        mpz_sqrt(sn, n);
        mpz_sqrt(sd, d);
        mpz_t t1, t2;
        mpz_init(t1); mpz_init(t2);
        mpz_mul(t1, sn, sn);
        int perfn = mpz_cmp(t1, n) == 0;
        mpz_mul(t2, sd, sd);
        int perfd = mpz_cmp(t2, d) == 0;
        if (perfn && perfd) {
            mpq_t res; mpq_init(res);
            mpq_set_num(res, sn);
            mpq_set_den(res, sd);
            mpq_canonicalize(res);
            RVal *r = make_exact_q(res);
            mpq_clear(res);
            mpz_clear(t1); mpz_clear(t2);
            mpz_clear(n); mpz_clear(d); mpz_clear(sn); mpz_clear(sd);
            mpq_clear(q);
            return reg(r);
        }
        mpz_clear(t1); mpz_clear(t2);
        mpz_clear(n); mpz_clear(d); mpz_clear(sn); mpz_clear(sd);
    }
    mpq_t posq; mpq_init(posq);
    mpq_abs(posq, q);
    mpq_clear(q);
    RVal *posv = make_exact_q(posq);
    mpq_clear(posq);
    mpfr_t out; mpfr_init2(out, WORK_P + GUARD_P);
    if (!mpfr_unary(F_SQRT, posv, out, WORK_P + GUARD_P)) { mpfr_clear(out); set_err(7); return 0; }
    RVal *r = approx_from_guard(out);
    mpfr_clear(out);
    return r ? reg(r) : 0;
}

int64_t blood_radix_num_abs(int64_t h) {
    set_err(0);
    RVal *v = ptr(h); if (!v) { set_err(7); return 0; }
    if (v->kind == RK_COMPLEX) {
        RVal *a2 = v_mul(v->re, v->re); if (!a2) return 0;
        RVal *b2 = v_mul(v->im, v->im); if (!b2) return 0;
        RVal *s = v_add(a2, b2); if (!s) return 0;
        RVal *r = ptr(blood_radix_num_sqrt(reg(s)));
        return r ? reg(vclone(r)) : 0;
    }
    if (v->kind == RK_TEXT) { set_err(7); return 0; }
    if (v->kind == RK_EXACT) {
        mpq_t q; mpq_init(q);
        mpq_abs(q, v->q);
        RVal *r = make_exact_q(q);
        mpq_clear(q);
        return reg(r);
    }
    RVal *r = make_approx_fresh(WORK_P);
    mpfr_abs(r->f, v->f, RM);
    return reg(r);
}

// ---------------------------------------------------------------------------
// rounding family / mod / pow / factorial
// ---------------------------------------------------------------------------

static int rounding_op(RVal *v, int op, RVal **out) {
    if (!v || v->kind == RK_COMPLEX || v->kind == RK_TEXT) { set_err(7); return 0; }
    mpq_t q; mpq_init(q);
    if (!to_ratio(v, q)) { mpq_clear(q); set_err(7); return 0; }
    int inexact = (v->kind != RK_EXACT);
    mpz_t n;
    mpz_init(n);
    switch (op) {
        case 0: mpz_fdiv_q(n, mpq_numref(q), mpq_denref(q)); break; // floor
        case 1: mpz_cdiv_q(n, mpq_numref(q), mpq_denref(q)); break; // ceil
        case 2: mpz_tdiv_q(n, mpq_numref(q), mpq_denref(q)); break; // trunc
        case 3: {
            // fract: r - trunc(r)
            mpz_t t; mpz_init(t);
            mpz_tdiv_q(t, mpq_numref(q), mpq_denref(q));
            mpq_t tq; mpq_init(tq);
            mpq_set_z(tq, t);
            mpq_sub(q, q, tq);
            mpq_clear(tq); mpz_clear(t);
            mpz_clear(n); mpq_clear(q);
            RVal *res;
            if (inexact) {
                mpfr_t f; mpfr_init2(f, WORK_P);
                mpq_t qq; mpq_init(qq);
                // use v to get ratio then subtract
                mpq_init(qq);
                to_ratio(v, qq);
                mpz_t tt; mpz_init(tt);
                mpz_tdiv_q(tt, mpq_numref(qq), mpq_denref(qq));
                mpq_t tqq; mpq_init(tqq);
                mpq_set_z(tqq, tt);
                mpq_sub(qq, qq, tqq);
                mpfr_set_q(f, qq, RM);
                res = make_approx_prec(f, WORK_P);
                mpfr_clear(f); mpq_clear(qq); mpq_clear(tqq); mpz_clear(tt);
            } else {
                mpq_t q2; mpq_init(q2);
                to_ratio(v, q2);
                mpz_t tt; mpz_init(tt);
                mpz_tdiv_q(tt, mpq_numref(q2), mpq_denref(q2));
                mpq_t tqq; mpq_init(tqq);
                mpq_set_z(tqq, tt);
                mpq_sub(q2, q2, tqq);
                res = make_exact_q(q2);
                mpq_clear(q2); mpq_clear(tqq); mpz_clear(tt);
            }
            *out = res;
            return 1;
        }
        case 4: {
            // round half away from zero
            int neg = mpq_sgn(q) < 0;
            mpq_t aq; mpq_init(aq);
            mpq_abs(aq, q);
            // round(n/d) = floor((2n + d)/(2d))
            mpz_t num2, den2;
            mpz_init(num2); mpz_init(den2);
            mpz_mul_2exp(num2, mpq_numref(aq), 1);
            mpz_add(num2, num2, mpq_denref(aq));
            mpz_mul_2exp(den2, mpq_denref(aq), 1);
            mpz_fdiv_q(n, num2, den2);
            if (neg) mpz_neg(n, n);
            mpz_clear(num2); mpz_clear(den2);
            mpq_clear(aq);
            if (inexact) {
                mpfr_t f; mpfr_init2(f, WORK_P);
                mpfr_set_z(f, n, RM);
                RVal *res = make_approx_prec(f, WORK_P);
                mpfr_clear(f);
                *out = res;
            } else {
                *out = make_exact_z(n);
            }
            mpz_clear(n); mpq_clear(q);
            return 1;
        }
    }
    mpz_clear(n); mpq_clear(q);
    if (inexact) {
        // recompute value via to_ratio of v and apply op in mpq then convert
        // (handled generically below)
        mpq_t q2; mpq_init(q2);
        to_ratio(v, q2);
        mpz_t z; mpz_init(z);
        switch (op) {
            case 0: mpz_fdiv_q(z, mpq_numref(q2), mpq_denref(q2)); break;
            case 1: mpz_cdiv_q(z, mpq_numref(q2), mpq_denref(q2)); break;
            default: mpz_tdiv_q(z, mpq_numref(q2), mpq_denref(q2)); break;
        }
        mpfr_t f; mpfr_init2(f, WORK_P);
        mpfr_set_z(f, z, RM);
        RVal *res = make_approx_prec(f, WORK_P);
        mpfr_clear(f); mpz_clear(z); mpq_clear(q2);
        *out = res;
    } else {
        mpq_t q2; mpq_init(q2);
        to_ratio(v, q2);
        mpz_t z; mpz_init(z);
        switch (op) {
            case 0: mpz_fdiv_q(z, mpq_numref(q2), mpq_denref(q2)); break;
            case 1: mpz_cdiv_q(z, mpq_numref(q2), mpq_denref(q2)); break;
            default: mpz_tdiv_q(z, mpq_numref(q2), mpq_denref(q2)); break;
        }
        *out = make_exact_z(z);
        mpz_clear(z); mpq_clear(q2);
    }
    return 1;
}

int64_t blood_radix_num_floor(int64_t h) { set_err(0); RVal *o = NULL; if (!rounding_op(ptr(h), 0, &o)) return 0; return reg(o); }
int64_t blood_radix_num_ceil(int64_t h) { set_err(0); RVal *o = NULL; if (!rounding_op(ptr(h), 1, &o)) return 0; return reg(o); }
int64_t blood_radix_num_trunc(int64_t h) { set_err(0); RVal *o = NULL; if (!rounding_op(ptr(h), 2, &o)) return 0; return reg(o); }
int64_t blood_radix_num_fract(int64_t h) { set_err(0); RVal *o = NULL; if (!rounding_op(ptr(h), 3, &o)) return 0; return reg(o); }
int64_t blood_radix_num_round(int64_t h) { set_err(0); RVal *o = NULL; if (!rounding_op(ptr(h), 4, &o)) return 0; return reg(o); }

int64_t blood_radix_num_mod(int64_t ha, int64_t hb) {
    set_err(0);
    RVal *a = ptr(ha), *b = ptr(hb);
    if (!a || !b) { set_err(7); return 0; }
    if (is_zero_v(b)) { set_err(2); return 0; }
    if (a->kind == RK_COMPLEX || b->kind == RK_COMPLEX || a->kind == RK_TEXT || b->kind == RK_TEXT) {
        set_err(7); return 0;
    }
    int inexact = (a->kind != RK_EXACT || b->kind != RK_EXACT);
    mpq_t x, y; mpq_init(x); mpq_init(y);
    to_ratio(a, x); to_ratio(b, y);
    // floor(x/y)
    mpq_t q; mpq_init(q);
    mpq_div(q, x, y);
    mpz_t fl; mpz_init(fl);
    mpz_fdiv_q(fl, mpq_numref(q), mpq_denref(q));
    mpq_t flq; mpq_init(flq);
    mpq_set_z(flq, fl);
    mpq_t r; mpq_init(r);
    mpq_mul(flq, flq, y);
    mpq_sub(r, x, flq);
    RVal *res;
    if (inexact) {
        mpfr_t f; mpfr_init2(f, WORK_P);
        mpfr_set_q(f, r, RM);
        res = make_approx_prec(f, WORK_P);
        mpfr_clear(f);
    } else {
        res = make_exact_q(r);
    }
    mpq_clear(x); mpq_clear(y); mpq_clear(q); mpq_clear(flq); mpq_clear(r);
    mpz_clear(fl);
    return reg(res);
}

static RVal *pow_integral(RVal *base, const mpz_t n, int neg_flag);

// base ^ exp
static RVal *v_pow(RVal *base, RVal *exp) {
    if (is_zero_v(exp)) return make_exact_si(1);
    if (is_zero_v(base)) {
        if (exp->kind == RK_COMPLEX || exp->kind == RK_TEXT) { set_err(7); return NULL; }
        mpq_t q; mpq_init(q);
        int ok = to_ratio(exp, q);
        int neg = mpq_sgn(q) < 0;
        mpq_clear(q);
        if (!ok) { set_err(7); return NULL; }
        if (neg) { set_err(2); return NULL; }
        return make_exact_si(0);
    }
    mpz_t n;
    mpz_init(n);
    if (as_integral(exp, n)) {
        RVal *r = pow_integral(base, n, 0);
        mpz_clear(n);
        return r;
    }
    mpz_clear(n);
    if (base->kind == RK_COMPLEX) {
        RVal *l = c_ln(base->re, base->im); if (!l) return NULL;
        RVal *e = exp;
        if (exp->kind != RK_COMPLEX) {
            RVal *z = make_exact_si(0);
            e = make_complex(exp, z);
        }
        RVal *p = v_mul(e, l); if (!p) return NULL;
        RVal *re = (p->kind == RK_COMPLEX) ? p->re : p;
        RVal *im = (p->kind == RK_COMPLEX) ? p->im : make_exact_si(0);
        return c_exp(re, im);
    }
    if (base->kind == RK_TEXT || exp->kind == RK_TEXT) { set_err(7); return NULL; }
    mpq_t bq; mpq_init(bq);
    if (!to_ratio(base, bq)) { mpq_clear(bq); set_err(7); return NULL; }
    int bneg = mpq_sgn(bq) < 0;
    mpq_clear(bq);
    if (bneg) {
        RVal *z = make_exact_si(0);
        RVal *absb = v_sub(z, base); if (!absb) return NULL;
        RVal *l = real_unary(F_LN, absb); if (!l) return NULL;
        RVal *pi = mpfr_pi_val(WORK_P);
        RVal *e = make_complex(exp, make_exact_si(0));
        RVal *lc = make_complex(l, pi);
        RVal *p = v_mul(e, lc); if (!p) return NULL;
        RVal *re = (p->kind == RK_COMPLEX) ? p->re : p;
        RVal *im = (p->kind == RK_COMPLEX) ? p->im : make_exact_si(0);
        return c_exp(re, im);
    }
    RVal *l = real_unary(F_LN, base); if (!l) return NULL;
    RVal *p = v_mul(exp, l); if (!p) return NULL;
    if (p->kind == RK_COMPLEX) {
        RVal *re = p->re;
        RVal *im = p->im;
        return c_exp(re, im);
    }
    return real_unary(F_EXP, p);
}

static RVal *pow_integral(RVal *base, const mpz_t n, int neg_flag) {
    (void)neg_flag;
    int neg = mpz_sgn(n) < 0;
    mpz_t m;
    mpz_init(m);
    mpz_abs(m, n);
    if (!mpz_fits_slong_p(m)) { mpz_clear(m); set_err(7); return NULL; }
    unsigned long mi = mpz_get_ui(m);
    if (mi > (unsigned long)MAX_INT_OP) { mpz_clear(m); set_err(7); return NULL; }
    RVal *res = NULL;
    if (base->kind == RK_EXACT) {
        // size cap: base_bits * exp <= 8Mbit
        size_t bits = mpz_sizeinbase(mpq_numref(base->q), 2);
        size_t dbits = mpz_sizeinbase(mpq_denref(base->q), 2);
        size_t mb = mpz_sizeinbase(m, 2);
        if ((bits > 0 && bits > 8000000 / (mb ? mb : 1)) || (dbits > 0 && dbits > 8000000 / (mb ? mb : 1))) {
            mpz_clear(m); set_err(7); return NULL;
        }
        if (mi > 2147483647UL) { mpz_clear(m); set_err(7); return NULL; }
        mpz_t num, den;
        mpz_init(num); mpz_init(den);
        mpz_pow_ui(num, mpq_numref(base->q), mi);
        mpz_pow_ui(den, mpq_denref(base->q), mi);
        if (neg) { mpz_swap(num, den); }
        if (mpz_sgn(den) < 0) { mpz_neg(num, num); mpz_neg(den, den); }
        RVal *r = alloc_val(RK_EXACT);
        mpq_init(r->q);
        mpq_set_num(r->q, num);
        mpq_set_den(r->q, den);
        mpq_canonicalize(r->q);
        mpz_clear(num); mpz_clear(den);
        res = r;
    } else if (base->kind == RK_APPROX) {
        mpfr_t f; mpfr_init2(f, WORK_P);
        if (neg) mpfr_pow_si(f, base->f, -(long)mi, RM);
        else mpfr_pow_ui(f, base->f, mi, RM);
        if (!mpfr_known(f) || mpfr_nan_p(f)) { mpfr_clear(f); mpz_clear(m); set_err(7); return NULL; }
        RVal *r = make_approx_prec(f, WORK_P);
        mpfr_clear(f);
        res = r;
    } else if (base->kind == RK_COMPLEX) {
        if (mi <= 65536UL) {
            RVal *one_re = make_exact_si(1);
            RVal *one_im = make_exact_si(0);
            RVal *acc = make_complex(one_re, one_im);
            for (unsigned long i = 0; i < mi; i++) {
                acc = v_mul(acc, base);
                if (!acc) { mpz_clear(m); return NULL; }
            }
            if (neg) {
                RVal *one = make_exact_si(1);
                acc = v_div(one, acc);
            }
            res = acc;
        } else {
            RVal *l = c_ln(base->re, base->im);
            if (!l) { mpz_clear(m); return NULL; }
            RVal *nv;
            if (neg) {
                mpz_t t; mpz_init(t); mpz_neg(t, m);
                nv = make_exact_z(t);
                mpz_clear(t);
            } else {
                nv = make_exact_z(m);
            }
            RVal *z = make_exact_si(0);
            RVal *nc = make_complex(nv, z);
            RVal *p = v_mul(nc, l);
            if (!p) { mpz_clear(m); return NULL; }
            RVal *pre = (p->kind == RK_COMPLEX) ? p->re : p;
            RVal *pim = (p->kind == RK_COMPLEX) ? p->im : z;
            res = c_exp(pre, pim);
        }
    } else {
        set_err(7);
    }
    mpz_clear(m);
    return res;
}

int64_t blood_radix_num_pow(int64_t ha, int64_t hb) {
    set_err(0);
    RVal *r = v_pow(ptr(ha), ptr(hb));
    return r ? reg(r) : 0;
}

int64_t blood_radix_num_fact(int64_t h) {
    set_err(0);
    RVal *v = ptr(h);
    if (!v) { set_err(7); return 0; }
    if (v->kind == RK_COMPLEX || v->kind == RK_TEXT) { set_err(7); return 0; }
    mpz_t n; mpz_init(n);
    if (as_integral(v, n)) {
        if (mpz_sgn(n) < 0) { mpz_clear(n); set_err(7); return 0; }
        if (!mpz_fits_ulong_p(n) || mpz_get_ui(n) > MAX_FACTORIAL) { mpz_clear(n); set_err(7); return 0; }
        unsigned long k = mpz_get_ui(n);
        mpz_t acc; mpz_init(acc); mpz_set_ui(acc, 1);
        for (unsigned long i = 2; i <= k; i++) mpz_mul_ui(acc, acc, i);
        RVal *r = make_exact_z(acc);
        mpz_clear(acc); mpz_clear(n);
        return reg(r);
    }
    mpz_clear(n);
    // non-integer: gamma(x+1)
    RVal *x1 = v_add(v, make_exact_si(1));
    if (!x1) return 0;
    mpfr_t x; mpfr_init2(x, WORK_P + GUARD_P);
    if (!to_mpfr(x1, x, WORK_P + GUARD_P)) { mpfr_clear(x); set_err(7); return 0; }
    mpfr_t out; mpfr_init2(out, WORK_P + GUARD_P);
    mpfr_gamma(out, x, RM);
    if (!mpfr_number_p(out) || mpfr_nan_p(out)) {
        mpfr_clear(x); mpfr_clear(out); set_err(7); return 0;
    }
    RVal *r = approx_from_guard(out);
    mpfr_clear(x); mpfr_clear(out);
    return r ? reg(r) : 0;
}

// complex helpers: conj/arg/re/im
int64_t blood_radix_num_conj(int64_t h) {
    set_err(0);
    RVal *v = ptr(h); if (!v) { set_err(7); return 0; }
    if (v->kind != RK_COMPLEX) return h;
    RVal *nim = ptr(blood_radix_num_neg(reg(vclone(v->im))));
    if (!nim) return 0;
    return reg(make_complex(v->re, nim));
}
int64_t blood_radix_num_arg(int64_t h) {
    set_err(0);
    RVal *v = ptr(h); if (!v) { set_err(7); return 0; }
    if (v->kind != RK_COMPLEX) {
        if (is_negative_v(v)) {
            RVal *p = mpfr_pi_val(WORK_P);
            return reg(p);
        }
        return reg(make_exact_si(0));
    }
    if (is_zero_v(v->re) && is_zero_v(v->im)) return reg(make_exact_si(0));
    mpfr_t xr, xi, out;
    mpfr_init2(xr, WORK_P + GUARD_P);
    mpfr_init2(xi, WORK_P + GUARD_P);
    mpfr_init2(out, WORK_P + GUARD_P);
    to_mpfr(v->re, xr, WORK_P + GUARD_P);
    to_mpfr(v->im, xi, WORK_P + GUARD_P);
    mpfr_atan2(out, xi, xr, RM);
    RVal *r = approx_from_guard(out);
    mpfr_clear(xr); mpfr_clear(xi); mpfr_clear(out);
    return r ? reg(r) : 0;
}
int64_t blood_radix_num_re(int64_t h) {
    set_err(0);
    RVal *v = ptr(h); if (!v) { set_err(7); return 0; }
    if (v->kind == RK_COMPLEX) return reg(v->re);
    return h;
}
int64_t blood_radix_num_im(int64_t h) {
    set_err(0);
    RVal *v = ptr(h); if (!v) { set_err(7); return 0; }
    if (v->kind == RK_COMPLEX) return reg(v->im);
    return reg(make_exact_si(0));
}

// ---------------------------------------------------------------------------
// bitwise word ops
// ---------------------------------------------------------------------------

static int to_word(RVal *v, uint32_t bits, mpz_t out) {
    mpz_t n; mpz_init(n);
    if (!as_integral(v, n)) { mpz_clear(n); set_err(8); return 0; }
    mpz_t m; mpz_init(m);
    mpz_set_ui(m, 1);
    mpz_mul_2exp(m, m, bits);
    mpz_mod(out, n, m);
    if (mpz_sgn(out) < 0) mpz_add(out, out, m);
    mpz_clear(n); mpz_clear(m);
    return 1;
}
int64_t blood_radix_num_bit_not(int64_t h, uint32_t bits) {
    set_err(0);
    mpz_t x, m, r; mpz_init(x); mpz_init(m); mpz_init(r);
    if (!to_word(ptr(h), bits, x)) { mpz_clear(x); mpz_clear(m); mpz_clear(r); return 0; }
    mpz_set_ui(m, 1); mpz_mul_2exp(m, m, bits); mpz_sub_ui(m, m, 1);
    mpz_sub(r, m, x);
    RVal *res = make_exact_z(r);
    mpz_clear(x); mpz_clear(m); mpz_clear(r);
    return reg(res);
}
int64_t blood_radix_num_twos(int64_t h, uint32_t bits) {
    set_err(0);
    mpz_t x, m, r; mpz_init(x); mpz_init(m); mpz_init(r);
    if (!to_word(ptr(h), bits, x)) { mpz_clear(x); mpz_clear(m); mpz_clear(r); return 0; }
    mpz_set_ui(m, 1); mpz_mul_2exp(m, m, bits);
    mpz_neg(x, x);
    mpz_mod(r, x, m);
    RVal *res = make_exact_z(r);
    mpz_clear(x); mpz_clear(m); mpz_clear(r);
    return reg(res);
}
int64_t blood_radix_num_bswap(int64_t h, uint32_t bits) {
    set_err(0);
    mpz_t w, out, tmp, mask;
    mpz_init(w); mpz_init(out); mpz_init(tmp); mpz_init(mask);
    if (!to_word(ptr(h), bits, w)) { mpz_clear(w); mpz_clear(out); mpz_clear(tmp); mpz_clear(mask); return 0; }
    mpz_set_ui(out, 0);
    mpz_set_ui(mask, 0xFF);
    mpz_set(tmp, w);
    uint32_t bytes = bits / 8;
    for (uint32_t i = 0; i < bytes; i++) {
        mpz_t c; mpz_init(c);
        mpz_and(c, tmp, mask);
        mpz_mul_2exp(out, out, 8);
        mpz_ior(out, out, c);
        mpz_fdiv_q_2exp(tmp, tmp, 8);
        mpz_clear(c);
    }
    RVal *res = make_exact_z(out);
    mpz_clear(w); mpz_clear(out); mpz_clear(tmp); mpz_clear(mask);
    return reg(res);
}
static int64_t logic_op(int64_t ha, int64_t hb, uint32_t bits, int op) {
    set_err(0);
    RVal *a = ptr(ha), *b = ptr(hb);
    if (!a || !b) { set_err(7); return 0; }
    mpz_t x, y, r; mpz_init(x); mpz_init(y); mpz_init(r);
    if (!to_word(a, bits, x) || !to_word(b, bits, y)) {
        mpz_clear(x); mpz_clear(y); mpz_clear(r); return 0;
    }
    if (op == 0) mpz_and(r, x, y);
    else if (op == 1) mpz_ior(r, x, y);
    else mpz_xor(r, x, y);
    RVal *res = make_exact_z(r);
    mpz_clear(x); mpz_clear(y); mpz_clear(r);
    return reg(res);
}
int64_t blood_radix_num_bit_and(int64_t a, int64_t b, uint32_t bits) { return logic_op(a, b, bits, 0); }
int64_t blood_radix_num_bit_or(int64_t a, int64_t b, uint32_t bits) { return logic_op(a, b, bits, 1); }
int64_t blood_radix_num_bit_xor(int64_t a, int64_t b, uint32_t bits) { return logic_op(a, b, bits, 2); }

static int64_t shift_op(int64_t ha, int64_t hb, uint32_t bits, int left) {
    set_err(0);
    RVal *a = ptr(ha), *b = ptr(hb);
    if (!a || !b) { set_err(7); return 0; }
    mpz_t x, s; mpz_init(x); mpz_init(s);
    if (!to_word(a, bits, x)) { mpz_clear(x); mpz_clear(s); return 0; }
    if (!as_integral(b, s) || mpz_sgn(s) < 0) { mpz_clear(x); mpz_clear(s); set_err(8); return 0; }
    RVal *res;
    if (!mpz_fits_ulong_p(s) || mpz_get_ui(s) >= bits) {
        res = make_exact_si(0);
    } else {
        unsigned long sh = mpz_get_ui(s);
        if (left) {
            mpz_t m; mpz_init(m);
            mpz_set_ui(m, 1); mpz_mul_2exp(m, m, bits); mpz_sub_ui(m, m, 1);
            mpz_mul_2exp(x, x, sh);
            mpz_and(x, x, m);
            mpz_clear(m);
        } else {
            mpz_fdiv_q_2exp(x, x, sh);
        }
        res = make_exact_z(x);
    }
    mpz_clear(x); mpz_clear(s);
    return reg(res);
}
int64_t blood_radix_num_shl(int64_t a, int64_t b, uint32_t bits) { return shift_op(a, b, bits, 1); }
int64_t blood_radix_num_shr(int64_t a, int64_t b, uint32_t bits) { return shift_op(a, b, bits, 0); }

int64_t blood_radix_num_modexp(int64_t ha, int64_t hb, int64_t hp) {
    set_err(0);
    RVal *a = ptr(ha), *b = ptr(hb), *p = ptr(hp);
    if (!a || !b || !p) { set_err(7); return 0; }
    mpz_t x, y, m, r;
    mpz_init(x); mpz_init(y); mpz_init(m); mpz_init(r);
    if (!as_integral(a, x) || !as_integral(b, y) || !as_integral(p, m) ||
        mpz_sgn(y) < 0 || mpz_sgn(m) <= 0) {
        mpz_clear(x); mpz_clear(y); mpz_clear(m); mpz_clear(r);
        set_err(8); return 0;
    }
    mpz_powm(r, x, y, m);
    RVal *res = make_exact_z(r);
    mpz_clear(x); mpz_clear(y); mpz_clear(m); mpz_clear(r);
    return reg(res);
}

// ---------------------------------------------------------------------------
// formatting (format.rs parity)
// ---------------------------------------------------------------------------

static int cmp_pow10(const mpq_t r_abs, long d) {
    // compare r_abs with 10^d; r_abs >= 0
    mpz_t p, rhs, lhs;
    mpz_init(p); mpz_init(rhs); mpz_init(lhs);
    int res;
    if (d >= 0) {
        mpz_ui_pow_ui(p, 10, (unsigned long)d);
        mpz_mul(rhs, mpq_denref(r_abs), p);
        res = mpz_cmp(mpq_numref(r_abs), rhs);
    } else {
        mpz_ui_pow_ui(p, 10, (unsigned long)(-d));
        mpz_mul(lhs, mpq_numref(r_abs), p);
        res = mpz_cmp(lhs, mpq_denref(r_abs));
    }
    mpz_clear(p); mpz_clear(rhs); mpz_clear(lhs);
    return res < 0 ? -1 : (res > 0 ? 1 : 0);
}

static long d10_of(const mpq_t r_abs) {
    char *ns = mpz_get_str(NULL, 10, mpq_numref(r_abs));
    char *ds = mpz_get_str(NULL, 10, mpq_denref(r_abs));
    long dn = (long)strlen(ns), dd = (long)strlen(ds);
    free(ns); free(ds);
    long d = dn - dd;
    while (cmp_pow10(r_abs, d) < 0) d--;
    while (cmp_pow10(r_abs, d + 1) >= 0) d++;
    return d;
}

// round_scaled_radix: round(|r| * radix^k) half away from zero
static void round_scaled_radix(const mpq_t r_abs, long k, unsigned long radix, mpz_t out) {
    mpz_t num, den, rb, scale;
    mpz_init(num); mpz_init(den); mpz_init(rb); mpz_init(scale);
    mpz_set(num, mpq_numref(r_abs));
    mpz_set(den, mpq_denref(r_abs));
    mpz_set_ui(rb, radix);
    if (k >= 0) {
        mpz_pow_ui(scale, rb, (unsigned long)k);
        mpz_mul(num, num, scale);
    } else {
        mpz_pow_ui(scale, rb, (unsigned long)(-k));
        mpz_mul(den, den, scale);
    }
    // out = floor((2*num + den) / (2*den))
    mpz_mul_2exp(num, num, 1);
    mpz_add(num, num, den);
    mpz_mul_2exp(den, den, 1);
    mpz_fdiv_q(out, num, den);
    mpz_clear(num); mpz_clear(den); mpz_clear(rb); mpz_clear(scale);
}

static void group_digits_into(const char *int_part, char *out, size_t outcap) {
    size_t n = strlen(int_part);
    size_t pos = 0;
    for (size_t i = 0; i < n; i++) {
        if (i > 0 && (n - i) % 3 == 0 && pos + 1 < outcap) out[pos++] = ',';
        if (pos + 1 < outcap) out[pos++] = int_part[i];
    }
    out[pos] = 0;
}

// split rounded n into int_str and frac_str (padded to decimals in radix)
static void split_rounded(const mpz_t n, uint32_t decimals, unsigned long radix,
                          char *int_out, size_t icap, char *frac_out, size_t fcap) {
    mpz_t base, ip, fp;
    mpz_init(base); mpz_init(ip); mpz_init(fp);
    mpz_ui_pow_ui(base, radix, (unsigned long)decimals);
    if (mpz_sgn(n) == 0) { mpz_set_ui(ip, 0); mpz_set_ui(fp, 0); }
    else {
        mpz_fdiv_q(ip, n, base);
        mpz_fdiv_r(fp, n, base);
    }
    char *is = mpz_get_str(NULL, (int)radix, ip);
    size_t il = strlen(is);
    for (size_t i = 0; i < il; i++) if (is[i] >= 'a' && is[i] <= 'z') is[i] = (char)(is[i] - 32);
    if (il >= icap) il = icap - 1;
    memcpy(int_out, is, il);
    int_out[il] = 0;
    free(is);
    if (decimals == 0) { frac_out[0] = 0; }
    else {
        char *fs = mpz_get_str(NULL, (int)radix, fp);
        size_t fl = strlen(fs);
        for (size_t i = 0; i < fl; i++) if (fs[i] >= 'a' && fs[i] <= 'z') fs[i] = (char)(fs[i] - 32);
        size_t need = decimals;
        size_t pos = 0;
        if (fl < need) {
            for (size_t i = 0; i < need - fl && pos + 1 < fcap; i++) frac_out[pos++] = '0';
        }
        for (size_t i = 0; i < fl && pos + 1 < fcap; i++) frac_out[pos++] = fs[i];
        frac_out[pos] = 0;
        free(fs);
    }
    mpz_clear(base); mpz_clear(ip); mpz_clear(fp);
}

static void finish_frac(char *frac, int trailing) {
    if (trailing) return;
    size_t n = strlen(frac);
    while (n > 0 && frac[n - 1] == '0') frac[--n] = 0;
}

static void plain_from(const mpz_t n, int neg, uint32_t decimals, int trailing, int group,
                       char *out, size_t cap) {
    char int_part[8192], frac_full[4096];
    split_rounded(n, decimals, 10, int_part, sizeof(int_part), frac_full, sizeof(frac_full));
    finish_frac(frac_full, trailing);
    int is_zero = mpz_sgn(n) == 0;
    char ip[9000];
    if (group && strlen(int_part) > 3) group_digits_into(int_part, ip, sizeof(ip));
    else snprintf(ip, sizeof(ip), "%s", int_part);
    snprintf(out, cap, "%s%s%s%s",
             (is_zero || !neg) ? "" : "\xE2\x88\x92",
             ip,
             frac_full[0] ? "." : "",
             frac_full);
}

static void zero_str(uint32_t decimals, int trailing, char *out, size_t cap) {
    if (trailing && decimals > 0) {
        size_t pos = 0;
        if (cap > 3) { out[pos++] = '0'; out[pos++] = '.'; }
        for (uint32_t i = 0; i < decimals && pos + 1 < cap; i++) out[pos++] = '0';
        out[pos] = 0;
    } else if (cap > 1) {
        out[0] = '0'; out[1] = 0;
    }
}

static void sup_exp(long e, char *out, size_t cap) {
    char buf[64];
    snprintf(buf, sizeof(buf), "%ld", e);
    size_t pos = 0;
    for (const char *p = buf; *p && pos + 1 < cap; p++) {
        const char *g = NULL;
        switch (*p) {
            case '-': g = "\xE2\x81\xBB"; break;
            case '0': g = "\xE2\x81\xB0"; break;
            case '1': g = "\xC2\xB9"; break;
            case '2': g = "\xC2\xB2"; break;
            case '3': g = "\xC2\xB3"; break;
            case '4': g = "\xE2\x81\xB4"; break;
            case '5': g = "\xE2\x81\xB5"; break;
            case '6': g = "\xE2\x81\xB6"; break;
            case '7': g = "\xE2\x81\xB7"; break;
            case '8': g = "\xE2\x81\xB8"; break;
            case '9': g = "\xE2\x81\xB9"; break;
            default: continue;
        }
        size_t gl = strlen(g);
        if (pos + gl + 1 > cap) break;
        memcpy(out + pos, g, gl);
        pos += gl;
    }
    out[pos] = 0;
}

static void sci_from(const mpq_t r_abs, int neg, uint32_t decimals, int trailing, char *out, size_t cap) {
    if (mpq_sgn(r_abs) == 0) { zero_str(decimals, trailing, out, cap); return; }
    long d10 = d10_of(r_abs);
    long n_sig = (long)decimals + 1;
    mpz_t n; mpz_init(n);
    round_scaled_radix(r_abs, n_sig - 1 - d10, 10, n);
    if (mpz_sgn(n) == 0) { zero_str(decimals, trailing, out, cap); mpz_clear(n); return; }
    char *digits = mpz_get_str(NULL, 10, n);
    size_t dl = strlen(digits);
    if ((long)dl > n_sig) d10 += 1;
    char frac[4096];
    size_t fpos = 0;
    for (size_t i = 1; i < dl && fpos < decimals && fpos + 1 < sizeof(frac); i++) frac[fpos++] = digits[i];
    if (trailing) {
        while (fpos < decimals && fpos + 1 < sizeof(frac)) frac[fpos++] = '0';
    } else {
        while (fpos > 0 && frac[fpos - 1] == '0') fpos--;
    }
    frac[fpos] = 0;
    char expb[256];
    sup_exp(d10, expb, sizeof(expb));
    if (fpos > 0) snprintf(out, cap, "%s%c.%s\xC3\x97" "10%s", neg ? "\xE2\x88\x92" : "", digits[0], frac, expb);
    else snprintf(out, cap, "%s%c\xC3\x97" "10%s", neg ? "\xE2\x88\x92" : "", digits[0], expb);
    free(digits);
    mpz_clear(n);
}

static void eng_from(const mpq_t r_abs, int neg, uint32_t decimals, int trailing, char *out, size_t cap) {
    if (mpq_sgn(r_abs) == 0) { zero_str(decimals, trailing, out, cap); return; }
    long d10 = d10_of(r_abs);
    if (d10 >= -3 && d10 <= 2) {
        mpz_t n; mpz_init(n);
        round_scaled_radix(r_abs, (long)decimals, 10, n);
        plain_from(n, neg, decimals, trailing, 0, out, cap);
        mpz_clear(n);
        return;
    }
    long e3 = 3 * ((d10 >= 0 ? d10 : d10 - 2) / 3);
    // div_euclid(3) for negative: C division truncates toward zero
    long int_digits = d10 - e3 + 1;
    mpz_t n; mpz_init(n);
    round_scaled_radix(r_abs, (int_digits + (long)decimals) - 1 - d10, 10, n);
    char *digits = mpz_get_str(NULL, 10, n);
    size_t dl = strlen(digits);
    size_t want = (size_t)(int_digits + (long)decimals);
    int guard = 0;
    while (dl > want && guard < 4) {
        d10 += 1;
        long eu = d10 >= 0 ? d10 / 3 : -(((-d10) + 2) / 3);
        e3 = 3 * eu;
        int_digits = d10 - e3 + 1;
        free(digits);
        round_scaled_radix(r_abs, (int_digits + (long)decimals) - 1 - d10, 10, n);
        digits = mpz_get_str(NULL, 10, n);
        dl = strlen(digits);
        want = (size_t)(int_digits + (long)decimals);
        guard++;
    }
    if (mpz_sgn(n) == 0) { zero_str(decimals, trailing, out, cap); free(digits); mpz_clear(n); return; }
    char frac[4096];
    size_t fpos = 0;
    for (size_t i = (size_t)int_digits; i < dl && fpos < decimals && fpos + 1 < sizeof(frac); i++) frac[fpos++] = digits[i];
    if (trailing) { while (fpos < decimals && fpos + 1 < sizeof(frac)) frac[fpos++] = '0'; }
    else { while (fpos > 0 && frac[fpos - 1] == '0') fpos--; }
    frac[fpos] = 0;
    char intpart[256];
    size_t ipn = (size_t)int_digits < sizeof(intpart) - 1 ? (size_t)int_digits : sizeof(intpart) - 1;
    memcpy(intpart, digits, ipn);
    intpart[ipn] = 0;
    char expb[256];
    sup_exp(e3, expb, sizeof(expb));
    if (fpos > 0) snprintf(out, cap, "%s%s.%s\xC3\x97" "10%s", neg ? "\xE2\x88\x92" : "", intpart, frac, expb);
    else snprintf(out, cap, "%s%s\xC3\x97" "10%s", neg ? "\xE2\x88\x92" : "", intpart, expb);
    free(digits);
    mpz_clear(n);
}

// format id: 0 automatic, 1 fixed, 2 scientific, 3 engineering
// base radix: 10 or 2/8/16
static void real_decimal_str(const RVal *v, int fmt, uint32_t decimals, int trailing, int group, char *out, size_t cap) {
    mpq_t q; mpq_init(q);
    if (!to_ratio(v, q)) { snprintf(out, cap, "0"); mpq_clear(q); return; }
    int neg = mpq_sgn(q) < 0;
    mpq_t ar; mpq_init(ar);
    mpq_abs(ar, q);
    if (fmt == 0) {
        int big = cmp_pow10(ar, 12) >= 0;
        int small = mpq_sgn(ar) != 0 && cmp_pow10(ar, -6) < 0;
        if (big || small) {
            sci_from(ar, neg, decimals, trailing, out, cap);
        } else {
            mpz_t n; mpz_init(n);
            round_scaled_radix(ar, (long)decimals, 10, n);
            plain_from(n, neg, decimals, trailing, group, out, cap);
            mpz_clear(n);
        }
    } else if (fmt == 2) {
        int is_int = mpz_cmp_ui(mpq_denref(ar), 1) == 0;
        int lt_ten = cmp_pow10(ar, 1) < 0;
        if (is_int && lt_ten) {
            mpz_t n; mpz_init(n);
            round_scaled_radix(ar, (long)decimals, 10, n);
            plain_from(n, neg, decimals, trailing, group, out, cap);
            mpz_clear(n);
        } else {
            sci_from(ar, neg, decimals, trailing, out, cap);
        }
    } else if (fmt == 3) {
        eng_from(ar, neg, decimals, trailing, out, cap);
    } else {
        mpz_t n; mpz_init(n);
        round_scaled_radix(ar, (long)decimals, 10, n);
        char int_part[8192], frac_full[4096];
        split_rounded(n, decimals, 10, int_part, sizeof(int_part), frac_full, sizeof(frac_full));
        size_t il = strlen(int_part);
        if (il > 13) {
            char head[14];
            memcpy(head, int_part, 13);
            head[13] = 0;
            char hg[32];
            if (group) group_digits_into(head, hg, sizeof(hg));
            else snprintf(hg, sizeof(hg), "%s", head);
            snprintf(out, cap, "%s%s\xE2\x80\xA6", (neg && mpz_sgn(n) != 0) ? "\xE2\x88\x92" : "", hg);
        } else {
            plain_from(n, neg, decimals, trailing, group, out, cap);
        }
        mpz_clear(n);
    }
    mpq_clear(ar);
    mpq_clear(q);
}

static void real_base_str(const RVal *v, int base, uint32_t decimals, char *out, size_t cap) {
    unsigned long radix = base == 2 ? 2 : base == 8 ? 8 : base == 16 ? 16 : 10;
    mpq_t q; mpq_init(q);
    if (!to_ratio(v, q)) { snprintf(out, cap, "0"); mpq_clear(q); return; }
    int neg = mpq_sgn(q) < 0;
    mpq_t ar; mpq_init(ar);
    mpq_abs(ar, q);
    mpz_t n; mpz_init(n);
    round_scaled_radix(ar, (long)decimals, radix, n);
    if (mpz_sgn(n) == 0) {
        snprintf(out, cap, "0");
    } else {
        char int_part[8192], frac_full[4096];
        split_rounded(n, decimals, radix, int_part, sizeof(int_part), frac_full, sizeof(frac_full));
        finish_frac(frac_full, 0);
        snprintf(out, cap, "%s%s%s%s", neg ? "\xE2\x88\x92" : "", int_part,
                 frac_full[0] ? "." : "", frac_full);
    }
    mpz_clear(n); mpq_clear(ar); mpq_clear(q);
}

static void format_val(const RVal *v, int fmt, uint32_t decimals, int trailing, int group, int base,
                       char *out, size_t cap);

static void complex_str(RVal *re, RVal *im, int fmt, uint32_t decimals, int trailing, int group, int base,
                        char *out, size_t cap) {
    extern int64_t blood_radix_num_abs(int64_t);
    set_err(0);
    RVal *im_abs = ptr(blood_radix_num_abs(reg(vclone(im))));
    if (!im_abs) im_abs = im;
    // im_is_one: compare with exact 1
    int im_is_one = 0;
    mpq_t q1, qi; mpq_init(q1); mpq_init(qi);
    if (to_ratio(im_abs, qi)) {
        if (mpq_cmp_ui(qi, 1, 1) == 0) im_is_one = 1;
    }
    mpq_clear(q1); mpq_clear(qi);
    char coef[16384];
    if (im_is_one) coef[0] = 0;
    else format_val(im_abs, fmt, decimals, trailing, group, base, coef, sizeof(coef));
    int im_neg = is_negative_v(im);
    if (is_zero_v(re)) {
        if (im_is_one) {
            snprintf(out, cap, "%si", im_neg ? "\xE2\x88\x92" : "");
        } else {
            snprintf(out, cap, "%s%si", im_neg ? "\xE2\x88\x92" : "", coef);
        }
        return;
    }
    char repart[16384];
    format_val(re, fmt, decimals, trailing, group, base, repart, sizeof(repart));
    snprintf(out, cap, "%s%c%si", repart, im_neg ? '-' : '+', coef);
    if (im_neg) {
        char tmp[40000];
        snprintf(tmp, sizeof(tmp), "%s\xE2\x88\x92%si", repart, coef);
        snprintf(out, cap, "%s", tmp);
    }
}

// Positional base rendering with up to `decimals` fractional digits
// (porting render_in_base in format.rs; no scientific notation).
int64_t blood_radix_num_render_base(int64_t h, int32_t base, uint32_t decimals,
                                    uint8_t *out, size_t cap) {
    set_err(0);
    RVal *v = ptr(h);
    if (!v || !out || cap == 0) return -1;
    if (decimals > 15) decimals = 15;
    char buf[65536];
    if (v->kind == RK_TEXT) {
        snprintf(buf, sizeof buf, "%s", v->text);
    } else if (v->kind == RK_COMPLEX) {
        complex_str(v->re, v->im, 0, decimals, 0, 0, base, buf, sizeof buf);
    } else {
        real_base_str(v, base, decimals, buf, sizeof buf);
    }
    size_t n = strlen(buf);
    if (n >= cap) n = cap - 1;
    memcpy(out, buf, n);
    out[n] = 0;
    return (int64_t)n;
}

static void format_val(const RVal *v, int fmt, uint32_t decimals, int trailing, int group, int base,
                       char *out, size_t cap) {
    if (v->kind == RK_TEXT) { snprintf(out, cap, "%s", v->text); return; }
    if (v->kind == RK_COMPLEX) {
        complex_str(v->re, v->im, fmt, decimals, trailing, group, base, out, cap);
        return;
    }
    if (base != 10) {
        real_base_str(v, base, decimals, out, cap);
        return;
    }
    real_decimal_str(v, fmt, decimals, trailing, group, out, cap);
}

int64_t blood_radix_num_format(int64_t h, int32_t fmt, uint32_t decimals, int32_t trailing, int32_t group,
                               int32_t base, uint8_t *out, size_t cap) {
    set_err(0);
    RVal *v = ptr(h);
    if (!v || !out || cap == 0) return -1;
    if (decimals > 15) decimals = 15;
    char *buf = (char *)malloc(65536);
    if (!buf) return -1;
    format_val(v, fmt, decimals, trailing != 0, group != 0, base, buf, 65536);
    size_t n = strlen(buf);
    if (n >= cap) n = cap - 1;
    memcpy(out, buf, n);
    out[n] = 0;
    free(buf);
    return (int64_t)n;
}

// compact serialization (persist compatibility)
int64_t blood_radix_num_to_compact(int64_t h, uint8_t *out, size_t cap) {
    set_err(0);
    RVal *v = ptr(h);
    if (!v || !out || cap == 0) return -1;
    char *buf = NULL;
    size_t len = 0;
    FILE *f = open_memstream(&buf, &len);
    if (!f) return -1;
    if (v->kind == RK_EXACT) {
        char *ns = mpz_get_str(NULL, 10, mpq_numref(v->q));
        char *ds = mpz_get_str(NULL, 10, mpq_denref(v->q));
        fprintf(f, "E:%s/%s", ns, ds);
        free(ns); free(ds);
    } else if (v->kind == RK_APPROX) {
        mpz_t m; mpz_init(m);
        if (mpfr_zero_p(v->f)) {
            fprintf(f, "A:0");
            mpz_clear(m);
        } else {
            mpfr_exp_t e = mpfr_get_z_2exp(m, v->f);
            int sign = mpz_sgn(m) < 0;
            mpz_abs(m, m);
            size_t bits = mpz_sizeinbase(m, 2);
            size_t nwords = (bits + 63) / 64;
            if (nwords == 0) nwords = 1;
            char *mhex = mpz_get_str(NULL, 16, m);
            long eraw = (long)e + (long)(nwords * 64);
            fprintf(f, "A:%s;%zu;%c;%ld", mhex, nwords, sign ? '-' : '+', eraw);
            free(mhex);
            mpz_clear(m);
        }
    } else if (v->kind == RK_COMPLEX) {
        int64_t rh = reg(vclone(v->re));
        int64_t ih = reg(vclone(v->im));
        uint8_t b1[32768], b2[32768];
        int64_t l1 = blood_radix_num_to_compact(rh, b1, sizeof(b1));
        int64_t l2 = blood_radix_num_to_compact(ih, b2, sizeof(b2));
        if (l1 < 0 || l2 < 0) { fclose(f); free(buf); return -1; }
        fprintf(f, "C:%.*s;%.*s", (int)l1, (char *)b1, (int)l2, (char *)b2);
    } else {
        fprintf(f, "T:%s", v->text);
    }
    fclose(f);
    if (!buf) return -1;
    size_t n = len;
    if (n >= cap) n = cap - 1;
    memcpy(out, buf, n);
    out[n] = 0;
    free(buf);
    return (int64_t)n;
}

static RVal *parse_compact_buf(const char *s) {
    if (!strncmp(s, "E:", 2)) {
        const char *rest = s + 2;
        const char *slash = strchr(rest, '/');
        if (!slash) { set_err(1); return NULL; }
        char ns[8192], ds[8192];
        size_t nl = (size_t)(slash - rest);
        if (nl >= sizeof(ns) || strlen(slash + 1) >= sizeof(ds)) { set_err(1); return NULL; }
        memcpy(ns, rest, nl); ns[nl] = 0;
        strcpy(ds, slash + 1);
        mpz_t nu, de; mpz_init(nu); mpz_init(de);
        if (mpz_set_str(nu, ns, 10) != 0 || mpz_set_str(de, ds, 10) != 0 || mpz_sgn(de) == 0) {
            mpz_clear(nu); mpz_clear(de); set_err(1); return NULL;
        }
        RVal *v = alloc_val(RK_EXACT);
        mpq_init(v->q);
        mpq_set_num(v->q, nu); mpq_set_den(v->q, de);
        mpq_canonicalize(v->q);
        mpz_clear(nu); mpz_clear(de);
        return v;
    }
    if (!strncmp(s, "A:", 2)) {
        const char *rest = s + 2;
        if (!strcmp(rest, "0")) {
            RVal *v = make_approx_fresh(WORK_P);
            return v;
        }
        char tmp[65536];
        snprintf(tmp, sizeof(tmp), "%s", rest);
        char *p = tmp;
        char *mhex = strsep(&p, ";");
        char *nstr = strsep(&p, ";");
        char *sstr = strsep(&p, ";");
        char *estr = strsep(&p, ";");
        if (!mhex || !nstr || !sstr || !estr) { set_err(1); return NULL; }
        long nwords = atol(nstr);
        long eraw = atol(estr);
        int neg = !strcmp(sstr, "-");
        mpz_t m; mpz_init(m);
        if (mpz_set_str(m, mhex, 16) != 0 || nwords <= 0) { mpz_clear(m); set_err(1); return NULL; }
        if (neg) mpz_neg(m, m);
        long eff = eraw - nwords * 64;
        mpq_t q; mpq_init(q);
        if (eff >= 0) {
            mpz_mul_2exp(m, m, (unsigned long)eff);
            mpq_set_z(q, m);
        } else {
            mpz_t den; mpz_init(den);
            mpz_set_ui(den, 1);
            mpz_mul_2exp(den, den, (unsigned long)(-eff));
            mpq_set_num(q, m); mpq_set_den(q, den);
            mpq_canonicalize(q);
            mpz_clear(den);
        }
        RVal *v = make_approx_fresh(WORK_P);
        mpfr_set_q(v->f, q, RM);
        mpq_clear(q); mpz_clear(m);
        return v;
    }
    if (!strncmp(s, "C:", 2)) {
        const char *rest = s + 2;
        // split at ';' not inside nested compact? re/im serializations contain
        // semicolons for A:; use bracket scan: exact split by matching depth is
        // complex; instead re/im each parse cumulatively.
        // Find split point where second part starts a valid compact prefix after ';'.
        // For E:/T:/C: semicolons are only separators; A: has internal semicolons.
        // Try each ';' and parse both halves.
        for (const char *sp = rest; (sp = strchr(sp, ';')); sp++) {
            size_t l1 = (size_t)(sp - rest);
            if (l1 == 0 || l1 >= 32768) continue;
            char a[32768];
            memcpy(a, rest, l1); a[l1] = 0;
            RVal *re = parse_compact_buf(a);
            if (!re) { set_err(1); continue; }
            RVal *im = parse_compact_buf(sp + 1);
            if (im) return make_complex(re, im);
            set_err(1);
        }
        set_err(1);
        return NULL;
    }
    if (!strncmp(s, "T:", 2)) return make_text(s + 2);
    set_err(1);
    return NULL;
}

int64_t blood_radix_num_from_compact(const char *s) {
    set_err(0);
    if (!s) { set_err(1); return 0; }
    RVal *v = parse_compact_buf(s);
    return v ? reg(v) : 0;
}

// exact integer from integral value must not be freed; helper for UI base
int64_t blood_radix_num_from_double(double d) {
    set_err(0);
    char buf[64];
    snprintf(buf, sizeof(buf), "%.17g", d);
    RVal *v = exact_from_decimal(buf);
    // mark as approx? conversion values are exact-ish; keep exact
    return reg(v);
}

// One drawn byte from /dev/urandom for opt-in chaos (reference chaos.rs).
int64_t blood_radix_num_urandom_byte(void) {
    set_err(0);
    FILE *f = fopen("/dev/urandom", "rb");
    if (!f) { set_err(7); return -1; }
    unsigned char b = 0;
    size_t n = fread(&b, 1, 1, f);
    fclose(f);
    if (n != 1) { set_err(7); return -1; }
    return (int64_t)b;
}

/* end of numeric core */

// Non-numeric text result (function-definition confirmation).
int64_t blood_radix_num_text(const char *s) {
    set_err(0);
    if (!s) s = "";
    return reg(make_text(s));
}

// Fresh pseudo-random exact rational in [0, 1) with a 64-bit denominator.
int64_t blood_radix_num_random_unit(void) {
    set_err(0);
    FILE *f = fopen("/dev/urandom", "rb");
    if (!f) { set_err(7); return 0; }
    unsigned char b[8];
    unsigned long long w = 0;
    for (int tries = 0; tries < 64; tries++) {
        if (fread(b, 1, 8, f) != 8) { fclose(f); set_err(7); return 0; }
        w = 0;
        for (int i = 0; i < 8; i++) w = (w << 8) | b[i];
        if (w >= (1ULL << 30)) break;
    }
    fclose(f);
    mpz_t num, den;
    mpz_init_set_ui(num, (unsigned long)(w >> 32));
    mpz_mul_2exp(num, num, 32);
    mpz_add_ui(num, num, (unsigned long)(w & 0xFFFFFFFFULL));
    mpz_init_set_ui(den, 1);
    mpz_mul_2exp(den, den, 64);
    RVal *v = alloc_val(RK_EXACT);
    mpq_init(v->q);
    mpq_set_num(v->q, num);
    mpq_set_den(v->q, den);
    mpq_canonicalize(v->q);
    mpz_clear(num); mpz_clear(den);
    return reg(v);
}
