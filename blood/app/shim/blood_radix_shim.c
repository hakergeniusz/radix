// Headerless C23 shim for Radix: window width, single-instance D-Bus check,
// and non-blocking background HTTP rate fetch via GIO with an 8s timeout.
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

typedef int gboolean;
typedef char gchar;
typedef void GObject;
typedef void GCancellable;
typedef void GFile;
typedef void GAsyncResult;
typedef void GMainContext;
typedef void GError;
typedef struct { void *data; void *next; } GSList;
typedef struct { void *handle; } GtkWindow;

#define G_BUS_TYPE_SESSION 2
#define G_IO_ERROR_CANCELLED 19

extern GSList *gtk_window_list_toplevels(void);
extern gboolean gtk_is_window(void *object);
extern void gtk_window_set_default_size(GtkWindow *window, int width, int height);
extern void g_slist_free(GSList *list);
extern GObject *g_bus_get_sync(int bus_type, GCancellable *cancellable, GError **error);
extern gboolean g_bus_name_has_owner(GObject *connection, const char *name, GError **error);
extern void g_object_unref(void *object);
extern GObject *g_object_ref(void *object);
extern GFile *g_file_new_for_uri(const char *uri);
extern GCancellable *g_cancellable_new(void);
extern void g_cancellable_cancel(GCancellable *cancellable);
extern void g_file_load_contents_async(GFile *file, GCancellable *cancellable,
    void (*callback)(GObject *, GAsyncResult *, void *), void *user_data);
extern gboolean g_file_load_contents_finish(GFile *file, GAsyncResult *res,
    char **contents, size_t *length, char **etag, GError **error);
extern GMainContext *g_main_context_new(void);
extern void g_main_context_push_thread_default(GMainContext *context);
extern void g_main_context_pop_thread_default(GMainContext *context);
extern gboolean g_main_context_iteration(GMainContext *context, gboolean may_block);
extern void g_main_context_unref(GMainContext *context);
extern int64_t g_get_monotonic_time(void);
extern void g_usleep(unsigned long microseconds);
extern void g_free(void *mem);
extern int g_error_matches(const GError *error, int domain, int code);
extern int gtk_is_initialized(void);
extern int gtk_widget_get_width(void *widget);
extern int gtk_widget_get_height(void *widget);
extern void gtk_list_box_row_set_activatable(void *row, int activatable);
extern void *gtk_button_new_from_icon_name(const char *icon_name);
extern void gtk_widget_set_valign(void *widget, int align);
extern void gtk_list_box_set_activate_on_single_click(void *box, int single);
extern void *gtk_settings_get_default(void);
extern void gtk_init(void);
extern void g_object_set(void *object, const char *property, ...);

extern char *getenv(const char *name);

void blood_radix_pin_decorations(void) {
    gtk_init();
    void *settings = gtk_settings_get_default();
    if (settings) {
        g_object_set(settings, "gtk-decoration-layout", ":close", NULL);
        if (getenv("RADIX_DISABLE_ANIMATIONS")) {
            g_object_set(settings, "gtk-enable-animations", 0, NULL);
        }
    }
}

int32_t blood_radix_bus_has_owner(const char *name) {
    if (!name) return 0;
    GObject *conn = g_bus_get_sync(G_BUS_TYPE_SESSION, NULL, NULL);
    if (!conn) return 0;
    int32_t owned = g_bus_name_has_owner(conn, name, NULL) ? 1 : 0;
    g_object_unref(conn);
    return owned;
}

void blood_radix_set_width(int32_t width) {
    if (width <= 0) return;
    if (!gtk_is_initialized()) return;
    GSList *list = gtk_window_list_toplevels();
    for (GSList *it = list; it != NULL; it = it->next) {
        if (it->data) {
            gtk_window_set_default_size((GtkWindow *)it->data, width, 615);
            break;
        }
    }
    g_slist_free(list);
}

#define FETCH_CAP 262144u
static uint8_t g_fetch_buf[FETCH_CAP];
static volatile int32_t g_fetch_len = -1;
static volatile int32_t g_fetch_state = 0; // 0 idle, 1 running, 2 ready, 3 failed
static char *g_fetch_url = NULL;

typedef struct {
    GFile *file;
    GMainContext *ctx;
    GCancellable *cancel;
    int done;
} FetchJob;

static void fetch_cb(GObject *source, GAsyncResult *res, void *user_data) {
    (void)source;
    FetchJob *job = (FetchJob *)user_data;
    char *contents = NULL;
    size_t len = 0;
    if (g_file_load_contents_finish(job->file, res, &contents, &len, NULL, NULL)
        && contents && len > 0) {
        if (len > FETCH_CAP) len = FETCH_CAP;
        memcpy(g_fetch_buf, contents, len);
        g_fetch_len = (int32_t)len;
        __atomic_store_n(&g_fetch_state, 2, __ATOMIC_RELEASE);
    } else {
        __atomic_store_n(&g_fetch_state, 3, __ATOMIC_RELEASE);
    }
    if (contents) g_free(contents);
    job->done = 1;
}

static void *fetch_worker(void *arg) {
    FetchJob *job = (FetchJob *)arg;
    g_main_context_push_thread_default(job->ctx);
    g_file_load_contents_async(job->file, job->cancel, fetch_cb, job);
    int64_t start = g_get_monotonic_time();
    while (!job->done && g_get_monotonic_time() - start < 8000000LL) {
        g_main_context_iteration(job->ctx, false);
        if (!job->done) g_usleep(10000);
    }
    if (!job->done) {
        g_cancellable_cancel(job->cancel);
        for (int i = 0; i < 20 && !job->done; i++) {
            g_main_context_iteration(job->ctx, false);
            g_usleep(5000);
        }
        __atomic_store_n(&g_fetch_state, 3, __ATOMIC_RELEASE);
    }
    g_main_context_pop_thread_default(job->ctx);
    g_object_unref(job->file);
    g_object_unref(job->cancel);
    g_main_context_unref(job->ctx);
    free(job);
    return NULL;
}

// Returns 1 if a new fetch was started, 0 if one is already running.
int32_t blood_radix_start_fetch(const char *url) {
    int32_t expected = 0;
    if (!__atomic_compare_exchange_n(&g_fetch_state, &expected, 1, false,
                                     __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) {
        return 0;
    }
    if (!url) { __atomic_store_n(&g_fetch_state, 3, __ATOMIC_RELEASE); return 0; }
    if (g_fetch_url) { free(g_fetch_url); g_fetch_url = NULL; }
    size_t n = strlen(url) + 1u;
    g_fetch_url = (char *)malloc(n);
    if (!g_fetch_url) { __atomic_store_n(&g_fetch_state, 3, __ATOMIC_RELEASE); return 0; }
    memcpy(g_fetch_url, url, n);
    FetchJob *job = (FetchJob *)calloc(1u, sizeof(FetchJob));
    if (!job) { __atomic_store_n(&g_fetch_state, 3, __ATOMIC_RELEASE); return 0; }
    job->file = g_file_new_for_uri(g_fetch_url);
    job->ctx = g_main_context_new();
    job->cancel = g_cancellable_new();
    pthread_t tid;
    if (pthread_create(&tid, NULL, fetch_worker, job) != 0) {
        g_object_unref(job->file);
        g_object_unref(job->cancel);
        g_main_context_unref(job->ctx);
        free(job);
        __atomic_store_n(&g_fetch_state, 3, __ATOMIC_RELEASE);
        return 0;
    }
    pthread_detach(tid);
    return 1;
}

// 0 pending/running, 1 ready, 2 failed.
int32_t blood_radix_poll_fetch(void) {
    return __atomic_load_n(&g_fetch_state, __ATOMIC_ACQUIRE);
}

int64_t blood_radix_take_rates(uint8_t *out, size_t cap) {
    int32_t state = __atomic_load_n(&g_fetch_state, __ATOMIC_ACQUIRE);
    if (state != 2) return -1;
    int32_t len = g_fetch_len;
    if (len < 0 || (size_t)len > cap) {
        __atomic_store_n(&g_fetch_state, 0, __ATOMIC_RELEASE);
        return -1;
    }
    memcpy(out, g_fetch_buf, (size_t)len);
    __atomic_store_n(&g_fetch_state, 0, __ATOMIC_RELEASE);
    return (int64_t)len;
}

// ---------------------------------------------------------------------------
// Native Libadwaita/GTK surfaces: rich GMenus (sections + radio indicators),
// native About/Shortcuts dialogs, and live mode window resizing.
// ---------------------------------------------------------------------------
typedef unsigned long BloodGulong;
typedef void (*BloodGCallback)(void);

extern gboolean gtk_widget_has_css_class(void *widget, const char *css_class);
extern void *gtk_widget_get_first_child(void *widget);
extern void *gtk_widget_get_next_sibling(void *widget);
extern void gtk_menu_button_set_menu_model(void *button, void *model);
extern void gtk_menu_button_popup(void *button);
extern unsigned int g_timeout_add(unsigned int interval, int (*function)(void *), void *data);
extern void *gtk_window_get_application(void *window);
extern void *g_menu_new(void);
extern void g_menu_append_section(void *menu, const char *label, void *section);
extern void g_menu_append_item(void *menu, void *item);
extern void *g_menu_item_new(const char *label, const char *action);
extern void g_menu_item_set_action_and_target_value(void *item, const char *action, void *target);
extern void *g_variant_new_string(const char *string);
extern const void *g_variant_get_type(void *value);
extern gboolean g_variant_is_of_type(void *value, const void *type);
extern const char *g_variant_get_string(void *value, size_t *length);
extern void *g_simple_action_new_stateful(const char *name, const void *parameter_type, void *state);
extern void g_simple_action_set_state(void *action, void *value);
extern void g_action_map_add_action(void *map, void *action);
extern void g_action_group_activate_action(void *group, const char *name, void *parameter);
extern BloodGulong g_signal_connect_data(void *instance, const char *signal, BloodGCallback cb, void *data, void *destroy, int flags);
extern void g_object_unref(void *object);
extern void *g_object_ref_sink(void *object);
extern void *adw_about_dialog_new(void);
extern void adw_about_dialog_set_application_name(void *self, const char *value);
extern void adw_about_dialog_set_application_icon(void *self, const char *value);
extern void adw_about_dialog_set_developer_name(void *self, const char *value);
extern void adw_about_dialog_set_developers(void *self, const char * const *developers);
extern void adw_about_dialog_set_version(void *self, const char *value);
extern void adw_about_dialog_set_website(void *self, const char *value);
extern void adw_about_dialog_set_issue_url(void *self, const char *value);
extern void adw_about_dialog_set_copyright(void *self, const char *value);
extern void adw_about_dialog_set_license_type(void *self, int license);
extern void *adw_shortcuts_dialog_new(void);
extern void adw_shortcuts_dialog_add(void *self, void *section);
extern void *adw_shortcuts_section_new(const char *title);
extern void adw_shortcuts_section_add(void *self, void *item);
extern void *adw_shortcuts_item_new(const char *title, const char *accelerator);
extern void adw_dialog_present(void *self, void *parent);
extern gboolean adw_dialog_close(void *self);

static void *g_rdx_app = NULL;
static void *g_rdx_mode_action = NULL;
static void *g_rdx_fmt_action = NULL;
static void *g_rdx_theme_action = NULL;
static char g_rdx_cached_labels[4096] = "";
static int32_t g_rdx_cached_history = -1;
static void *g_rdx_cached_main_btn = NULL;
static void *g_rdx_cached_mode_btn = NULL;

static const char *MODE_KEY_BY_INDEX(int32_t i) {
    static const char *keys[6] = { "basic", "advanced", "financial", "programming", "conversion", "keyboard" };
    if (i < 0 || i > 5) return "basic";
    return keys[i];
}
static const char *FORMAT_KEY_BY_INDEX(int32_t i) {
    static const char *keys[4] = { "automatic", "fixed", "scientific", "engineering" };
    if (i < 0 || i > 3) return "automatic";
    return keys[i];
}
static const char *SCHEME_KEY_BY_INDEX(int32_t i) {
    static const char *keys[3] = { "system", "light", "dark" };
    if (i < 0 || i > 2) return "system";
    return keys[i];
}

static void rdx_set_action_state(void *action, const char *value) {
    if (!action || !value) return;
    g_simple_action_set_state(action, g_variant_new_string(value));
}

static void rdx_forward_prefix(const char *prefix, const char *suffix) {
    if (!g_rdx_app || !suffix) return;
    char name[96];
    size_t n = strlen(prefix);
    if (n > 64u) n = 64u;
    memcpy(name, prefix, n);
    size_t m = strlen(suffix);
    if (n + m + 1u >= sizeof(name)) m = sizeof(name) - n - 2u;
    memcpy(name + n, suffix, m);
    name[n + m] = '\0';
    g_action_group_activate_action(g_rdx_app, name, NULL);
}

static void on_rdx_mode_activate(void *action, void *param, void *data) {
    (void)data;
    if (!param) return;
    const char *key = g_variant_get_string(param, NULL);
    if (!key) return;
    rdx_set_action_state(action, key);
    if (g_rdx_app) g_action_group_activate_action(g_rdx_app, key, NULL);
}
static void on_rdx_format_activate(void *action, void *param, void *data) {
    (void)data;
    if (!param) return;
    const char *key = g_variant_get_string(param, NULL);
    if (!key) return;
    rdx_set_action_state(action, key);
    rdx_forward_prefix("format-", key);
}
static void on_rdx_theme_activate(void *action, void *param, void *data) {
    (void)data;
    if (!param) return;
    const char *key = g_variant_get_string(param, NULL);
    if (!key) return;
    rdx_set_action_state(action, key);
    rdx_forward_prefix("theme-", key);
}

static void rdx_ensure_actions(void *app) {
    if (!app) return;
    if (g_rdx_app == app && g_rdx_mode_action) return;
    g_rdx_app = app;
    void *mode_type = (void *)g_variant_get_type(g_variant_new_string("basic"));
    g_rdx_mode_action = g_simple_action_new_stateful("radix-mode", mode_type, g_variant_new_string("basic"));
    g_rdx_fmt_action = g_simple_action_new_stateful("radix-result-format", mode_type, g_variant_new_string("automatic"));
    g_rdx_theme_action = g_simple_action_new_stateful("radix-theme", mode_type, g_variant_new_string("system"));
    g_signal_connect_data(g_rdx_mode_action, "activate", (BloodGCallback)on_rdx_mode_activate, NULL, NULL, 0);
    g_signal_connect_data(g_rdx_fmt_action, "activate", (BloodGCallback)on_rdx_format_activate, NULL, NULL, 0);
    g_signal_connect_data(g_rdx_theme_action, "activate", (BloodGCallback)on_rdx_theme_activate, NULL, NULL, 0);
    g_action_map_add_action(app, g_rdx_mode_action);
    g_action_map_add_action(app, g_rdx_fmt_action);
    g_action_map_add_action(app, g_rdx_theme_action);
}

static void *rdx_find_class(void *widget, const char *cls) {
    if (!widget) return NULL;
    if (gtk_widget_has_css_class(widget, cls)) return widget;
    void *child = gtk_widget_get_first_child(widget);
    while (child) {
        void *found = rdx_find_class(child, cls);
        if (found) return found;
        child = gtk_widget_get_next_sibling(child);
    }
    return NULL;
}

static void *rdx_find_root(void **main_btn, void **mode_btn) {
    *main_btn = NULL;
    *mode_btn = NULL;
    GSList *list = gtk_window_list_toplevels();
    void *root = NULL;
    for (GSList *it = list; it != NULL; it = it->next) {
        if (!it->data) continue;
        void *m = rdx_find_class(it->data, "radix-main-menu");
        void *md = rdx_find_class(it->data, "radix-mode-menu");
        if (m || md) {
            *main_btn = m;
            *mode_btn = md;
            root = it->data;
            break;
        }
    }
    g_slist_free(list);
    return root;
}

static void rdx_menu_add(void *menu, const char *label, const char *action) {
    void *item = g_menu_item_new(label, action);
    g_menu_append_item(menu, item);
    g_object_unref(item);
}
static void rdx_menu_add_target(void *menu, const char *label, const char *action, const char *target) {
    void *item = g_menu_item_new(label, NULL);
    g_menu_item_set_action_and_target_value(item, action, g_variant_new_string(target));
    g_menu_append_item(menu, item);
    g_object_unref(item);
}

static void rdx_split_lines(const char *text, char **lines, int max_lines, char *buf, size_t cap) {
    if (cap == 0u) return;
    if (!text) text = "";
    strncpy(buf, text, cap - 1u);
    buf[cap - 1u] = '\0';
    int n = 0;
    char *p = buf;
    lines[n++] = p;
    while (*p && n < max_lines) {
        if (*p == '\n') {
            *p = '\0';
            lines[n++] = p + 1;
        }
        p++;
    }
    while (n < max_lines) lines[n++] = "";
}

void blood_radix_sync_ui(const char *text, int32_t mode, int32_t format, int32_t scheme, int32_t has_history, const char *fx_data, const char *vars_data);
void blood_radix_sync_dialog(int32_t kind, const char *data);
static void rdx_apply_pickers(void *root, const char *fx_data, const char *vars_data);

static char g_rdx_pending_labels[4096] = "";
static int32_t g_rdx_pending_mode = 0;
static int32_t g_rdx_pending_format = 0;
static int32_t g_rdx_pending_scheme = 0;
static int32_t g_rdx_pending_history = 1;
static char g_rdx_pending_fx[16384] = "";
static char g_rdx_pending_vars[16384] = "";
static int32_t g_rdx_retry_count = 0;
static unsigned int g_rdx_retry_id = 0;
static int32_t g_rdx_pending_dialog_kind = 0;
static char g_rdx_pending_dialog_data[8192] = "";
static int32_t g_rdx_dialog_retry_count = 0;
static unsigned int g_rdx_dialog_retry_id = 0;

static int rdx_retry_ui_cb(void *data) {
    (void)data;
    g_rdx_retry_id = 0;
    blood_radix_sync_ui(g_rdx_pending_labels, g_rdx_pending_mode, g_rdx_pending_format, g_rdx_pending_scheme, g_rdx_pending_history, g_rdx_pending_fx, g_rdx_pending_vars);
    return 0;
}
static void rdx_schedule_ui_retry(const char *text, int32_t mode, int32_t format, int32_t scheme, int32_t has_history, const char *fx_data, const char *vars_data) {
    if (!text) text = "";
    strncpy(g_rdx_pending_labels, text, sizeof(g_rdx_pending_labels) - 1u);
    g_rdx_pending_labels[sizeof(g_rdx_pending_labels) - 1u] = '\0';
    g_rdx_pending_mode = mode;
    g_rdx_pending_format = format;
    g_rdx_pending_scheme = scheme;
    g_rdx_pending_history = has_history;
    if (fx_data) {
        strncpy(g_rdx_pending_fx, fx_data, sizeof(g_rdx_pending_fx) - 1u);
        g_rdx_pending_fx[sizeof(g_rdx_pending_fx) - 1u] = '\0';
    } else {
        g_rdx_pending_fx[0] = '\0';
    }
    if (vars_data) {
        strncpy(g_rdx_pending_vars, vars_data, sizeof(g_rdx_pending_vars) - 1u);
        g_rdx_pending_vars[sizeof(g_rdx_pending_vars) - 1u] = '\0';
    } else {
        g_rdx_pending_vars[0] = '\0';
    }
    if (g_rdx_retry_count >= 100 || g_rdx_retry_id != 0u) return;
    g_rdx_retry_count++;
    g_rdx_retry_id = g_timeout_add(40u, rdx_retry_ui_cb, NULL);
}
static int rdx_retry_dialog_cb(void *data) {
    (void)data;
    g_rdx_dialog_retry_id = 0;
    blood_radix_sync_dialog(g_rdx_pending_dialog_kind, g_rdx_pending_dialog_data);
    return 0;
}
static void rdx_schedule_dialog_retry(int32_t kind, const char *data) {
    g_rdx_pending_dialog_kind = kind;
    if (data) {
        strncpy(g_rdx_pending_dialog_data, data, sizeof(g_rdx_pending_dialog_data) - 1u);
        g_rdx_pending_dialog_data[sizeof(g_rdx_pending_dialog_data) - 1u] = '\0';
    } else {
        g_rdx_pending_dialog_data[0] = '\0';
    }
    if (g_rdx_dialog_retry_count >= 100 || g_rdx_dialog_retry_id != 0u) return;
    g_rdx_dialog_retry_count++;
    g_rdx_dialog_retry_id = g_timeout_add(40u, rdx_retry_dialog_cb, NULL);
}

// Synchronize native menu chrome and action states. `text` has 21 newline
// separated localized labels: menu items, section headers, and mode labels.
void blood_radix_sync_ui(const char *text, int32_t mode, int32_t format, int32_t scheme, int32_t has_history, const char *fx_data, const char *vars_data) {
    if (!gtk_is_initialized()) return;
    void *main_btn = NULL;
    void *mode_btn = NULL;
    void *win = rdx_find_root(&main_btn, &mode_btn);
    if (!win) {
        rdx_schedule_ui_retry(text, mode, format, scheme, has_history, fx_data, vars_data);
        return;
    }
    g_rdx_retry_count = 0;
    void *app = gtk_window_get_application(win);
    if (!app) return;
    rdx_ensure_actions(app);
    rdx_apply_pickers(win, fx_data, vars_data);
    rdx_set_action_state(g_rdx_mode_action, MODE_KEY_BY_INDEX(mode));
    rdx_set_action_state(g_rdx_fmt_action, FORMAT_KEY_BY_INDEX(format));
    rdx_set_action_state(g_rdx_theme_action, SCHEME_KEY_BY_INDEX(scheme));
    if (!main_btn && !mode_btn) return;
    if (!text) text = "";
    if (main_btn == g_rdx_cached_main_btn && mode_btn == g_rdx_cached_mode_btn &&
        g_rdx_cached_history == has_history && strcmp(g_rdx_cached_labels, text) == 0) {
        return;
    }
    strncpy(g_rdx_cached_labels, text, sizeof(g_rdx_cached_labels) - 1u);
    g_rdx_cached_labels[sizeof(g_rdx_cached_labels) - 1u] = '\0';
    g_rdx_cached_history = has_history;
    g_rdx_cached_main_btn = main_btn;
    g_rdx_cached_mode_btn = mode_btn;

    char buf[4096];
    char *L[24];
    rdx_split_lines(text, L, 24, buf, sizeof(buf));

    if (main_btn) {
        void *menu = g_menu_new();
        void *sec = g_menu_new();
        rdx_menu_add(sec, L[0], "app.new-window");
        if (has_history) rdx_menu_add(sec, L[1], "app.clear-history");
        g_menu_append_section(menu, NULL, sec);
        g_object_unref(sec);

        sec = g_menu_new();
        rdx_menu_add_target(sec, L[3], "app.radix-result-format", "automatic");
        rdx_menu_add_target(sec, L[4], "app.radix-result-format", "fixed");
        rdx_menu_add_target(sec, L[5], "app.radix-result-format", "scientific");
        rdx_menu_add_target(sec, L[6], "app.radix-result-format", "engineering");
        g_menu_append_section(menu, L[2], sec);
        g_object_unref(sec);

        sec = g_menu_new();
        rdx_menu_add_target(sec, L[12], "app.radix-theme", "system");
        rdx_menu_add_target(sec, L[13], "app.radix-theme", "light");
        rdx_menu_add_target(sec, L[14], "app.radix-theme", "dark");
        g_menu_append_section(menu, L[11], sec);
        g_object_unref(sec);

        sec = g_menu_new();
        rdx_menu_add(sec, L[7], "app.preferences");
        rdx_menu_add(sec, L[8], "app.shortcuts");
        rdx_menu_add(sec, L[9], "app.help");
        g_menu_append_section(menu, NULL, sec);
        g_object_unref(sec);

        sec = g_menu_new();
        rdx_menu_add(sec, L[10], "app.about");
        g_menu_append_section(menu, NULL, sec);
        g_object_unref(sec);

        gtk_menu_button_set_menu_model(main_btn, menu);
        g_object_unref(menu);
    }
    if (mode_btn) {
        void *menu = g_menu_new();
        static const char *mode_targets[6] = { "basic", "advanced", "financial", "programming", "conversion", "keyboard" };
        for (int i = 0; i < 6; i++) {
            rdx_menu_add_target(menu, L[15 + i], "app.radix-mode", mode_targets[i]);
        }
        gtk_menu_button_set_menu_model(mode_btn, menu);
        g_object_unref(menu);
    }
}

static void *g_rdx_dialog = NULL;
static int32_t g_rdx_dialog_kind = 0;
static void rdx_prefs_cleanup(void);
static void rdx_prefs_build_and_present(void *win, const char *data);
static void rdx_prefs_update(const char *data);

static void on_rdx_dialog_closed(void *dialog, void *data) {
    (void)dialog;
    (void)data;
    g_rdx_dialog = NULL;
    int32_t closed_kind = g_rdx_dialog_kind;
    g_rdx_dialog_kind = 0;
    if (closed_kind == 5) rdx_prefs_cleanup();
    if (g_rdx_app) g_action_group_activate_action(g_rdx_app, "dialog-closed", NULL);
}

// Present/close native dialog surfaces. kind: 0 none, 3 About, 4 Shortcuts.
// `data` is the version string for About and packed shortcuts for Shortcuts.
void blood_radix_sync_dialog(int32_t kind, const char *data) {
    if (!gtk_is_initialized()) return;
    if (kind == 5 && g_rdx_dialog_kind == 5) {
        rdx_prefs_update(data);
        return;
    }
    if (kind == g_rdx_dialog_kind) return;
    if (g_rdx_dialog) {
        void *old = g_rdx_dialog;
        int32_t old_kind = g_rdx_dialog_kind;
        g_rdx_dialog = NULL;
        g_rdx_dialog_kind = 0;
        if (old_kind == 5) rdx_prefs_cleanup();
        adw_dialog_close(old);
    }
    if (kind != 3 && kind != 4 && kind != 5) return;
    void *main_btn = NULL;
    void *mode_btn = NULL;
    void *win = rdx_find_root(&main_btn, &mode_btn);
    if (!win) {
        rdx_schedule_dialog_retry(kind, data);
        return;
    }
    g_rdx_dialog_retry_count = 0;
    if (gtk_widget_get_width(win) <= 0) {
        rdx_schedule_dialog_retry(kind, data);
        return;
    }
    void *app = gtk_window_get_application(win);
    if (app) g_rdx_app = app;
    if (kind == 5) {
        rdx_prefs_build_and_present(win, data ? data : "");
        return;
    }
    if (kind == 3) {
        void *dlg = adw_about_dialog_new();
        g_object_ref_sink(dlg);
        adw_about_dialog_set_application_name(dlg, "Radix");
        adw_about_dialog_set_application_icon(dlg, "io.github.hakergeniusz.Radix");
        adw_about_dialog_set_developer_name(dlg, "hakergeniusz");
        static const char *devs[2] = { "hakergeniusz", NULL };
        adw_about_dialog_set_developers(dlg, devs);
        adw_about_dialog_set_version(dlg, data ? data : "51.0.0-rc.7");
        adw_about_dialog_set_website(dlg, "https://github.com/hakergeniusz/radix");
        adw_about_dialog_set_issue_url(dlg, "https://github.com/hakergeniusz/radix/issues");
        adw_about_dialog_set_copyright(dlg, "© 2026 The Radix Authors");
        adw_about_dialog_set_license_type(dlg, 7); // GTK_LICENSE_MIT_X11
        g_signal_connect_data(dlg, "closed", (BloodGCallback)on_rdx_dialog_closed, NULL, NULL, 0);
        g_rdx_dialog = dlg;
        g_rdx_dialog_kind = 3;
        adw_dialog_present(dlg, win);
        g_object_unref(dlg);
    } else {
        void *dlg = adw_shortcuts_dialog_new();
        g_object_ref_sink(dlg);
        char buf[8192];
        char *L[512];
        rdx_split_lines(data ? data : "", L, 512, buf, sizeof(buf));
        void *section = NULL;
        for (int i = 0; i < 512 && L[i][0] != '\0'; i++) {
            if (L[i][0] == 'S' && L[i][1] == '\t') {
                if (section) g_object_unref(section);
                section = adw_shortcuts_section_new(L[i] + 2);
                adw_shortcuts_dialog_add(dlg, section);
            } else if (L[i][0] == 'I' && L[i][1] == '\t' && section) {
                char *title = L[i] + 2;
                char *tab = strchr(title, '\t');
                if (!tab) continue;
                *tab = '\0';
                void *item = adw_shortcuts_item_new(title, tab + 1);
                adw_shortcuts_section_add(section, item);
                g_object_unref(item);
            }
        }
        if (section) g_object_unref(section);
        g_signal_connect_data(dlg, "closed", (BloodGCallback)on_rdx_dialog_closed, NULL, NULL, 0);
        g_rdx_dialog = dlg;
        g_rdx_dialog_kind = 4;
        adw_dialog_present(dlg, win);
        g_object_unref(dlg);
    }
}

void blood_radix_popup_main_menu(void) {
    if (!gtk_is_initialized()) return;
    void *main_btn = NULL;
    void *mode_btn = NULL;
    if (!rdx_find_root(&main_btn, &mode_btn)) return;
    if (main_btn) gtk_menu_button_popup(main_btn);
}

// ---------------------------------------------------------------------------
// Anchored f(x) and variables/constants picker popovers attached to keypad
// buttons. Built from catalog data supplied by Blood; row activation calls
// hidden app actions (`insert-fx-N` / `insert-var-N`).
// ---------------------------------------------------------------------------
extern void *gtk_popover_new(void);
extern void gtk_widget_set_parent(void *widget, void *parent);
extern void gtk_widget_unparent(void *widget);
extern void gtk_popover_popup(void *popover);
extern void gtk_popover_popdown(void *popover);
extern void gtk_popover_set_child(void *popover, void *child);
extern void *gtk_box_new(int orientation, int spacing);
extern void gtk_box_append(void *box, void *child);
extern void *gtk_label_new(const char *text);
extern void gtk_label_set_xalign(void *label, float xalign);
extern void gtk_widget_set_hexpand(void *widget, int expand);
extern void gtk_widget_set_visible(void *widget, int visible);
extern void gtk_widget_set_size_request(void *widget, int w, int h);
extern void gtk_widget_set_margin_start(void *widget, int margin);
extern void gtk_widget_set_margin_end(void *widget, int margin);
extern void gtk_widget_set_margin_top(void *widget, int margin);
extern void gtk_widget_set_margin_bottom(void *widget, int margin);
extern void gtk_widget_add_css_class(void *widget, const char *css_class);
extern void *gtk_list_box_new(void);
extern void gtk_list_box_append(void *box, void *row);
extern void gtk_list_box_remove(void *box, void *row);
extern void *gtk_list_box_row_new(void);
extern void gtk_list_box_row_set_child(void *row, void *child);
extern void *gtk_scrolled_window_new(void);
extern void gtk_scrolled_window_set_child(void *sw, void *child);
extern void gtk_scrolled_window_set_policy(void *sw, int hpolicy, int vpolicy);
extern void *gtk_stack_new(void);
extern void gtk_stack_add_named(void *stack, void *child, const char *name);
extern void gtk_stack_set_visible_child_name(void *stack, const char *name);
extern void *gtk_search_entry_new(void);
extern void gtk_search_entry_set_placeholder_text(void *entry, const char *text);
extern const char *gtk_editable_get_text(void *editable);
extern void *gtk_image_new_from_icon_name(const char *icon_name);
extern void *g_object_set_data_full(void *object, const char *key, void *data, void (*destroy)(void *));
extern void *g_object_get_data(void *object, const char *key);
extern char *g_strdup(const char *str);
extern void g_free(void *mem);

typedef struct {
    char cat[48];
    char label[128];
    int32_t idx;
    char kind;
} RdxPickItem;

typedef struct {
    void *app;
    void *stack;
    void *list;
    void *search;
    void *popover;
    int32_t n;
    RdxPickItem items[160];
    char cats[32][48];
    int32_t ncat;
    int32_t in_results;
    char placeholder[64];
    char action_prefix[16];
} RdxPicker;

typedef struct {
    RdxPicker *p;
    int32_t kind; // 0 category, 1 back, 2 item
    int32_t idx;
    int32_t cat;
} RdxRowInfo;

static void rdx_pick_clear_list(void *list) {
    void *child = gtk_widget_get_first_child(list);
    while (child) {
        void *next = gtk_widget_get_next_sibling(child);
        gtk_list_box_remove(list, child);
        child = next;
    }
}

static int rdx_contains_ci(const char *hay, const char *needle) {
    if (!needle || !*needle) return 1;
    if (!hay) return 0;
    for (const char *h = hay; *h; h++) {
        const char *a = h;
        const char *b = needle;
        while (*a && *b) {
            char ca = *a;
            char cb = *b;
            if (ca >= 'A' && ca <= 'Z') ca = (char)(ca + 32);
            if (cb >= 'A' && cb <= 'Z') cb = (char)(cb + 32);
            if (ca != cb) break;
            a++;
            b++;
        }
        if (!*b) return 1;
    }
    return 0;
}

static void rdx_pick_add_row(RdxPicker *p, void *list, const char *label, int32_t kind, int32_t idx, int32_t cat, gboolean chevron) {
    void *row = gtk_list_box_row_new();
    void *box = gtk_box_new(0, 8);
    gtk_widget_set_margin_start(box, 14);
    gtk_widget_set_margin_end(box, 14);
    gtk_widget_set_margin_top(box, 11);
    gtk_widget_set_margin_bottom(box, 11);
    void *lbl = gtk_label_new(label ? label : "");
    gtk_label_set_xalign(lbl, 0.0f);
    gtk_widget_set_hexpand(lbl, 1);
    gtk_box_append(box, lbl);
    if (chevron) {
        void *img = gtk_image_new_from_icon_name("pan-end-symbolic");
        gtk_box_append(box, img);
    }
    gtk_list_box_row_set_child(row, box);
    gtk_list_box_row_set_activatable(row, 1);
    gtk_widget_set_visible(box, 1);
    gtk_widget_set_visible(lbl, 1);
    gtk_widget_set_visible(row, 1);
    RdxRowInfo *ri = (RdxRowInfo *)malloc(sizeof(RdxRowInfo));
    if (ri) {
        ri->p = p;
        ri->kind = kind;
        ri->idx = idx;
        ri->cat = cat;
        g_object_set_data_full(row, "rdx-ri", ri, free);
    }
    gtk_list_box_append(list, row);
}

static void rdx_pick_show_categories(RdxPicker *p) {
    if (!p || !p->list) return;
    rdx_pick_clear_list(p->list);
    p->in_results = 0;
    for (int32_t c = 0; c < p->ncat; c++) {
        rdx_pick_add_row(p, p->list, p->cats[c], 0, 0, c, 1);
    }
    (void)p;
}

static void rdx_pick_show_category(RdxPicker *p, int32_t cat) {
    if (!p || !p->list) return;
    rdx_pick_clear_list(p->list);
    p->in_results = 0;
    char back[96];
    size_t n = 3u;
    const char *prefix = "‹ ";
    memcpy(back, prefix, 3u);
    const char *name = (cat >= 0 && cat < p->ncat) ? p->cats[cat] : "";
    size_t m = strlen(name);
    if (n + m + 1u >= sizeof(back)) m = sizeof(back) - n - 1u;
    memcpy(back + n, name, m);
    back[n + m] = '\0';
    rdx_pick_add_row(p, p->list, back, 1, 0, cat, 0);
    char want_kind = (strcmp(p->action_prefix, "insert-fx-") == 0) ? 'F' : 'V';
    for (int32_t i = 0; i < p->n; i++) {
        if (p->items[i].kind == want_kind && p->items[i].idx >= 0) {
            // find item's category by comparing cat string with p->cats[cat]
            if (strcmp(p->items[i].cat, p->cats[cat]) == 0) {
                rdx_pick_add_row(p, p->list, p->items[i].label, 2, p->items[i].idx, cat, 0);
            }
        }
    }
    (void)p;
}

static void on_rdx_pick_search(void *search, void *data) {
    (void)search;
    RdxPicker *p = (RdxPicker *)data;
    if (!p) return;
    const char *q = gtk_editable_get_text(search);
    if (!q || !*q) {
        rdx_pick_show_categories(p);
        return;
    }
    rdx_pick_clear_list(p->list);
    p->in_results = 1;
    char want_kind = (strcmp(p->action_prefix, "insert-fx-") == 0) ? 'F' : 'V';
    for (int32_t i = 0; i < p->n; i++) {
        if (p->items[i].kind != want_kind) continue;
        if (rdx_contains_ci(p->items[i].label, q)) {
            rdx_pick_add_row(p, p->list, p->items[i].label, 2, p->items[i].idx, 0, 0);
        }
    }
    (void)p;
}

static void on_rdx_pick_row(void *box, void *row, void *data) {
    (void)box;
    (void)data;
    RdxRowInfo *ri = (RdxRowInfo *)g_object_get_data(row, "rdx-ri");
    if (!ri || !ri->p) return;
    RdxPicker *p = ri->p;
    if (ri->kind == 0) {
        rdx_pick_show_category(p, ri->cat);
    } else if (ri->kind == 1) {
        rdx_pick_show_categories(p);
    } else if (ri->kind == 2) {
        char action[64];
        size_t n = strlen(p->action_prefix);
        if (n > 48u) n = 48u;
        memcpy(action, p->action_prefix, n);
        int32_t idx = ri->idx;
        char digits[16];
        int dlen = 0;
        if (idx == 0) {
            digits[dlen++] = '0';
        } else {
            char tmp[16];
            int t = 0;
            while (idx > 0 && t < 15) {
                tmp[t++] = (char)('0' + (idx % 10));
                idx /= 10;
            }
            while (t > 0) digits[dlen++] = tmp[--t];
        }
        memcpy(action + n, digits, (size_t)dlen);
        action[n + (size_t)dlen] = '\0';
        if (p->app) g_action_group_activate_action(p->app, action, NULL);
        if (p->popover) gtk_popover_popdown(p->popover);
    }
}

static void on_rdx_pick_destroy(void *button, void *data) {
    (void)button;
    RdxPicker *p = (RdxPicker *)data;
    if (p && p->popover) {
        void *pop = p->popover;
        p->popover = NULL;
        gtk_widget_unparent(pop);
    }
}

static void on_rdx_pick_clicked(void *button, void *data) {
    (void)button;
    RdxPicker *p = (RdxPicker *)data;
    if (!p || !p->popover) return;
    rdx_pick_show_categories(p);
    const char *q = gtk_editable_get_text(p->search);
    if (q && *q) on_rdx_pick_search(p->search, p);
    gtk_popover_popup(p->popover);
}

static void rdx_free_picker(void *data) {
    RdxPicker *p = (RdxPicker *)data;
    if (p) free(p);
}

static void rdx_attach_picker(void *button, const char *data, int is_fx) {
    if (!button || !data) return;
    if (g_object_get_data(button, "rdx-picker")) return;
    RdxPicker *p = (RdxPicker *)calloc(1u, sizeof(RdxPicker));
    if (!p) return;
    strcpy(p->action_prefix, is_fx ? "insert-fx-" : "insert-var-");
    char buf[16384];
    char *L[256];
    rdx_split_lines(data, L, 256, buf, sizeof(buf));
    for (int i = 0; i < 256 && L[i][0] != '\0'; i++) {
        if (L[i][0] == 'P' && L[i][1] == '\t') {
            strncpy(p->placeholder, L[i] + 2, sizeof(p->placeholder) - 1u);
            continue;
        }
        if ((L[i][0] == 'F' || L[i][0] == 'V') && L[i][1] == '\t' && p->n < 160) {
            char *cat = L[i] + 2;
            char *t1 = strchr(cat, '\t');
            if (!t1) continue;
            *t1 = '\0';
            char *label = t1 + 1;
            char *t2 = strchr(label, '\t');
            if (!t2) continue;
            *t2 = '\0';
            int idx = 0;
            for (const char *d = t2 + 1; *d >= '0' && *d <= '9'; d++) idx = idx * 10 + (*d - '0');
            int cat_idx = -1;
            for (int c = 0; c < p->ncat; c++) {
                if (strcmp(p->cats[c], cat) == 0) { cat_idx = c; break; }
            }
            if (cat_idx < 0 && p->ncat < 32) {
                cat_idx = p->ncat++;
                strncpy(p->cats[cat_idx], cat, sizeof(p->cats[cat_idx]) - 1u);
            }
            RdxPickItem *it = &p->items[p->n++];
            strncpy(it->cat, cat, sizeof(it->cat) - 1u);
            strncpy(it->label, label, sizeof(it->label) - 1u);
            it->idx = idx;
            it->kind = L[i][0];
        }
    }
    void *popover = gtk_popover_new();
    gtk_widget_set_parent(popover, button);
    void *box = gtk_box_new(1, 6);
    gtk_widget_set_size_request(box, 260, 360);
    gtk_widget_set_margin_start(box, 8);
    gtk_widget_set_margin_end(box, 8);
    gtk_widget_set_margin_top(box, 8);
    gtk_widget_set_margin_bottom(box, 8);
    void *list = gtk_list_box_new();
    gtk_widget_add_css_class(list, "fx-menu");
    gtk_list_box_set_activate_on_single_click(list, 1);
    void *sw = gtk_scrolled_window_new();
    gtk_widget_set_hexpand(sw, 1);
    gtk_widget_set_size_request(sw, -1, 300);
    gtk_scrolled_window_set_policy(sw, 2, 1);
    gtk_scrolled_window_set_child(sw, list);
    void *search = gtk_search_entry_new();
    gtk_search_entry_set_placeholder_text(search, p->placeholder[0] ? p->placeholder : "Search");
    gtk_box_append(box, sw);
    gtk_box_append(box, search);
    gtk_popover_set_child(popover, box);
    p->stack = NULL;
    p->list = list;
    p->search = search;
    p->popover = popover;
    p->app = g_rdx_app;
    g_signal_connect_data(button, "clicked", (BloodGCallback)on_rdx_pick_clicked, p, NULL, 0);
    g_signal_connect_data(button, "destroy", (BloodGCallback)on_rdx_pick_destroy, p, NULL, 0);
    g_signal_connect_data(list, "row-activated", (BloodGCallback)on_rdx_pick_row, NULL, NULL, 0);
    g_signal_connect_data(search, "search-changed", (BloodGCallback)on_rdx_pick_search, p, NULL, 0);
    rdx_pick_show_categories(p);
    g_object_set_data_full(button, "rdx-picker", p, rdx_free_picker);
}

static void rdx_apply_pickers(void *root, const char *fx_data, const char *vars_data) {
    if (!root) return;
    void *fx_btn = rdx_find_class(root, "radix-fx-btn");
    if (fx_btn && fx_data && fx_data[0]) rdx_attach_picker(fx_btn, fx_data, 1);
    void *vars_btn = rdx_find_class(root, "radix-vars-btn");
    if (vars_btn && vars_data && vars_data[0]) rdx_attach_picker(vars_btn, vars_data, 0);
}

// ---------------------------------------------------------------------------
// Native AdwPreferencesDialog content, synchronized from Blood state and
// routing changes back through hidden parameterless app actions.
// ---------------------------------------------------------------------------
extern void *adw_preferences_dialog_new(void);
extern void adw_preferences_dialog_add(void *self, void *page);
extern void adw_preferences_dialog_set_search_enabled(void *self, int enabled);
extern void adw_dialog_set_title(void *self, const char *title);
extern void adw_dialog_set_content_width(void *self, int width);
extern void adw_dialog_set_content_height(void *self, int height);
extern void *adw_preferences_page_new(void);
extern void adw_preferences_page_add(void *self, void *group);
extern void *adw_preferences_group_new(void);
extern void adw_preferences_group_add(void *self, void *child);
extern void adw_preferences_group_set_title(void *self, const char *title);
extern void adw_preferences_row_set_title(void *self, const char *title);
extern void adw_action_row_set_subtitle(void *self, const char *subtitle);
extern void adw_action_row_set_title_lines(void *self, int title_lines);
extern void adw_action_row_set_activatable_widget(void *self, void *widget);
extern void adw_action_row_add_suffix(void *self, void *widget);
extern void *adw_action_row_new(void);
extern void *adw_switch_row_new(void);
extern void adw_switch_row_set_active(void *self, int active);
extern void *adw_spin_row_new_with_range(double min, double max, double step);
extern double adw_spin_row_get_value(void *self);
extern void adw_spin_row_set_value(void *self, double value);
extern void *adw_combo_row_new(void);
extern void adw_combo_row_set_model(void *self, void *model);
extern unsigned int adw_combo_row_get_selected(void *self);
extern void adw_combo_row_set_selected(void *self, unsigned int selected);
extern void *gtk_string_list_new(const char * const *strings);

extern void gtk_widget_set_sensitive(void *widget, int sensitive);
extern int gtk_widget_get_width(void *widget);
extern int gtk_widget_get_height(void *widget);

typedef struct {
    void *dialog;
    void *spin_dec;
    void *sw_trailing;
    void *sw_group;
    void *combo_angle;
    void *combo_word;
    void *sw_math;
    void *sw_bits;
    void *spin_bitpct;
    void *combo_refresh;
    void *combo_display;
    void *combo_show;
    void *row_fav;
    int32_t last_dec;
    int32_t last_bitpct;
    int32_t syncing;
    char labels[32][192];
    int32_t vals[12];
} RdxPrefs;

static RdxPrefs *g_rdx_prefs = NULL;
static void *g_rdx_prefs_win = NULL;
static int32_t g_rdx_prefs_old_w = 0;
static int32_t g_rdx_prefs_old_h = 0;
static int32_t g_rdx_prefs_swing = 0;
static void *g_rdx_restore_win = NULL;
static int32_t g_rdx_restore_w = 0;
static int32_t g_rdx_restore_h = 0;
static int rdx_restore_win_cb(void *data) {
    (void)data;
    if (g_rdx_restore_win && g_rdx_restore_w > 0 && g_rdx_restore_h > 0) {
        gtk_window_set_default_size(g_rdx_restore_win, g_rdx_restore_w, g_rdx_restore_h);
    }
    g_rdx_restore_win = NULL;
    g_rdx_restore_w = 0;
    g_rdx_restore_h = 0;
    return 0;
}

static int rdx_parse_int(const char **pp) {
    const char *p = *pp;
    int neg = 0;
    if (*p == '-') { neg = 1; p++; }
    int v = 0;
    while (*p >= '0' && *p <= '9') { v = v * 10 + (*p - '0'); p++; }
    if (*p == '\t') p++;
    *pp = p;
    return neg ? -v : v;
}

static void rdx_parse_prefs(const char *data, RdxPrefs *p, int want_labels) {
    char buf[8192];
    char *L[64];
    rdx_split_lines(data ? data : "", L, 64, buf, sizeof(buf));
    if (L[0][0] == 'V' && L[0][1] == '\t') {
        const char *q = L[0] + 2;
        for (int i = 0; i < 11; i++) p->vals[i] = rdx_parse_int(&q);
    }
    if (want_labels) {
        for (int i = 1; i < 32 && L[i][0] != '\0'; i++) {
            const char *src = (L[i][0] == 'L' && L[i][1] == '\t') ? L[i] + 2 : L[i];
            strncpy(p->labels[i - 1], src, sizeof(p->labels[0]) - 1u);
            p->labels[i - 1][sizeof(p->labels[0]) - 1u] = '\0';
        }
    }
}

static void rdx_prefs_activate(const char *action) {
    if (g_rdx_app && action) g_action_group_activate_action(g_rdx_app, action, NULL);
}

static void on_pref_switch(void *row, void *pspec, void *data) {
    (void)row;
    (void)pspec;
    if (!g_rdx_prefs || g_rdx_prefs->syncing) return;
    rdx_prefs_activate((const char *)data);
}

static void on_pref_combo(void *row, void *pspec, void *data) {
    (void)pspec;
    if (!g_rdx_prefs || g_rdx_prefs->syncing) return;
    unsigned int sel = adw_combo_row_get_selected(row);
    char action[64];
    const char *prefix = (const char *)data;
    size_t n = strlen(prefix);
    if (n > 56u) n = 56u;
    memcpy(action, prefix, n);
    action[n] = (char)('0' + (sel % 10u));
    action[n + 1u] = '\0';
    rdx_prefs_activate(action);
}

static void on_pref_spin_dec(void *row, void *pspec, void *data) {
    (void)pspec;
    (void)data;
    if (!g_rdx_prefs || g_rdx_prefs->syncing) return;
    int iv = (int)(adw_spin_row_get_value(row) + 0.5);
    int delta = iv - g_rdx_prefs->last_dec;
    g_rdx_prefs->last_dec = iv;
    for (int i = 0; i < delta; i++) rdx_prefs_activate("pref-dec-inc");
    for (int i = 0; i < -delta; i++) rdx_prefs_activate("pref-dec-dec");
}

static void on_pref_spin_bitpct(void *row, void *pspec, void *data) {
    (void)pspec;
    (void)data;
    if (!g_rdx_prefs || g_rdx_prefs->syncing) return;
    int iv = (int)(adw_spin_row_get_value(row) + 0.5);
    int delta = iv - g_rdx_prefs->last_bitpct;
    g_rdx_prefs->last_bitpct = iv;
    for (int i = 0; i < delta; i++) rdx_prefs_activate("pref-bitpct-inc");
    for (int i = 0; i < -delta; i++) rdx_prefs_activate("pref-bitpct-dec");
}

static void on_pref_favorites(void *row, void *data) {
    (void)row;
    (void)data;
    if (!g_rdx_prefs || g_rdx_prefs->syncing) return;
    rdx_prefs_activate("pref-favorites");
}

static void rdx_prefs_update(const char *data) {
    RdxPrefs *p = g_rdx_prefs;
    if (!p) return;
    rdx_parse_prefs(data, p, 0);
    p->syncing = 1;
    adw_spin_row_set_value(p->spin_dec, (double)p->vals[0]);
    adw_switch_row_set_active(p->sw_trailing, p->vals[1] ? 1 : 0);
    adw_switch_row_set_active(p->sw_group, p->vals[2] ? 1 : 0);
    adw_combo_row_set_selected(p->combo_angle, (unsigned int)p->vals[3]);
    adw_combo_row_set_selected(p->combo_word, (unsigned int)p->vals[4]);
    adw_switch_row_set_active(p->sw_math, p->vals[5] ? 1 : 0);
    adw_switch_row_set_active(p->sw_bits, p->vals[6] ? 1 : 0);
    adw_spin_row_set_value(p->spin_bitpct, (double)p->vals[7]);
    gtk_widget_set_sensitive(p->spin_bitpct, p->vals[6] ? 1 : 0);
    adw_combo_row_set_selected(p->combo_refresh, (unsigned int)p->vals[8]);
    adw_combo_row_set_selected(p->combo_display, (unsigned int)p->vals[9]);
    adw_combo_row_set_selected(p->combo_show, (unsigned int)p->vals[10]);
    p->last_dec = p->vals[0];
    p->last_bitpct = p->vals[7];
    p->syncing = 0;
}

static void *rdx_make_switch(RdxPrefs *p, const char *title, const char *action, int active) {
    (void)p;
    void *sw = adw_switch_row_new();
    adw_preferences_row_set_title(sw, title);
    adw_switch_row_set_active(sw, active ? 1 : 0);
    g_signal_connect_data(sw, "notify::active", (BloodGCallback)on_pref_switch, (void *)action, NULL, 0);
    gtk_widget_set_visible(sw, 1);
    return sw;
}

static void *rdx_make_combo(RdxPrefs *p, const char *title, const char * const *opts, unsigned int count, const char *prefix, unsigned int selected) {
    (void)p;
    void *row = adw_combo_row_new();
    adw_preferences_row_set_title(row, title);
    const char *list_opts[8];
    if (count > 7u) count = 7u;
    for (unsigned int i = 0; i < count; i++) list_opts[i] = opts[i];
    list_opts[count] = NULL;
    void *model = gtk_string_list_new(list_opts);
    adw_combo_row_set_model(row, model);
    adw_combo_row_set_selected(row, selected);
    g_object_unref(model);
    g_signal_connect_data(row, "notify::selected", (BloodGCallback)on_pref_combo, (void *)prefix, NULL, 0);
    gtk_widget_set_visible(row, 1);
    return row;
}

static void rdx_prefs_build_and_present(void *win, const char *data) {
    int32_t cw = gtk_widget_get_width(win);
    int32_t ch = gtk_widget_get_height(win);
    if (g_rdx_prefs_win != NULL && g_rdx_prefs_swing > 0) {
        g_rdx_prefs_swing--;
        rdx_schedule_dialog_retry(5, data);
        return;
    }
    if (cw > 0 && cw < 360) {
        if (g_rdx_prefs_win == NULL) {
            g_rdx_prefs_win = win;
            g_rdx_prefs_old_w = cw + 10;
            g_rdx_prefs_old_h = ch + 10;
            gtk_window_set_default_size(win, cw + 20, ch + 10);
            g_rdx_prefs_swing = 4;
        }
        rdx_schedule_dialog_retry(5, data);
        return;
    }
    RdxPrefs *p = (RdxPrefs *)calloc(1u, sizeof(RdxPrefs));
    if (!p) return;
    rdx_parse_prefs(data, p, 1);
    void *dlg = adw_preferences_dialog_new();
    g_object_ref_sink(dlg);
    adw_dialog_set_title(dlg, p->labels[0][0] ? p->labels[0] : "Preferences");
    adw_dialog_set_content_width(dlg, 360);
    adw_dialog_set_content_height(dlg, 590);
    adw_preferences_dialog_set_search_enabled(dlg, 0);
    void *page = adw_preferences_page_new();

    void *g1 = adw_preferences_group_new();
    adw_preferences_group_set_title(g1, p->labels[1]);
    void *spin_dec = adw_spin_row_new_with_range(0.0, 15.0, 1.0);
    adw_preferences_row_set_title(spin_dec, p->labels[2]);
    g_signal_connect_data(spin_dec, "notify::value", (BloodGCallback)on_pref_spin_dec, NULL, NULL, 0);
    gtk_widget_set_visible(spin_dec, 1);
    p->spin_dec = spin_dec;
    adw_preferences_group_add(g1, spin_dec);
    void *sw_trailing = rdx_make_switch(p, p->labels[3], "pref-trailing-toggle", p->vals[1]);
    p->sw_trailing = sw_trailing;
    adw_preferences_group_add(g1, sw_trailing);
    void *sw_group = rdx_make_switch(p, p->labels[4], "pref-group-toggle", p->vals[2]);
    p->sw_group = sw_group;
    adw_preferences_group_add(g1, sw_group);
    const char *angle_opts[4] = { p->labels[16], p->labels[17], p->labels[18], NULL };
    void *combo_angle = rdx_make_combo(p, p->labels[5], angle_opts, 3u, "pref-angle-", (unsigned int)p->vals[3]);
    p->combo_angle = combo_angle;
    adw_preferences_group_add(g1, combo_angle);
    const char *word_opts[5] = { p->labels[27], p->labels[28], p->labels[29], p->labels[30], NULL };
    void *combo_word = rdx_make_combo(p, p->labels[6], word_opts, 4u, "pref-word-", (unsigned int)p->vals[4]);
    p->combo_word = combo_word;
    adw_preferences_group_add(g1, combo_word);
    void *sw_math = rdx_make_switch(p, p->labels[7], "pref-math-toggle", p->vals[5]);
    p->sw_math = sw_math;
    adw_preferences_group_add(g1, sw_math);
    void *sw_bits = rdx_make_switch(p, p->labels[8], "pref-bitflips-toggle", p->vals[6]);
    p->sw_bits = sw_bits;
    adw_preferences_group_add(g1, sw_bits);
    void *spin_bitpct = adw_spin_row_new_with_range(0.0, 100.0, 1.0);
    adw_preferences_row_set_title(spin_bitpct, p->labels[9]);
    adw_action_row_set_subtitle(spin_bitpct, p->labels[10]);
    g_signal_connect_data(spin_bitpct, "notify::value", (BloodGCallback)on_pref_spin_bitpct, NULL, NULL, 0);
    gtk_widget_set_visible(spin_bitpct, 1);
    gtk_widget_set_sensitive(spin_bitpct, p->vals[6] ? 1 : 0);
    p->spin_bitpct = spin_bitpct;
    adw_preferences_group_add(g1, spin_bitpct);
    adw_preferences_page_add(page, g1);

    void *g2 = adw_preferences_group_new();
    adw_preferences_group_set_title(g2, p->labels[11]);
    const char *refresh_opts[5] = { p->labels[19], p->labels[20], p->labels[21], p->labels[22], NULL };
    void *combo_refresh = rdx_make_combo(p, p->labels[12], refresh_opts, 4u, "pref-refresh-", (unsigned int)p->vals[8]);
    p->combo_refresh = combo_refresh;
    adw_preferences_group_add(g2, combo_refresh);
    const char *display_opts[3] = { p->labels[23], p->labels[24], NULL };
    void *combo_display = rdx_make_combo(p, p->labels[13], display_opts, 2u, "pref-display-", (unsigned int)p->vals[9]);
    p->combo_display = combo_display;
    adw_preferences_group_add(g2, combo_display);
    const char *show_opts[3] = { p->labels[25], p->labels[26], NULL };
    void *combo_show = rdx_make_combo(p, p->labels[14], show_opts, 2u, "pref-show-", (unsigned int)p->vals[10]);
    adw_action_row_set_title_lines(combo_show, 2);
    p->combo_show = combo_show;
    adw_preferences_group_add(g2, combo_show);
    void *row_fav = adw_action_row_new();
    adw_preferences_row_set_title(row_fav, p->labels[15]);
    void *fav_btn = gtk_button_new_from_icon_name("go-next-symbolic");
    gtk_widget_add_css_class(fav_btn, "flat");
    gtk_widget_set_valign(fav_btn, 3);
    g_signal_connect_data(fav_btn, "clicked", (BloodGCallback)on_pref_favorites, NULL, NULL, 0);
    gtk_widget_set_visible(fav_btn, 1);
    adw_action_row_add_suffix(row_fav, fav_btn);
    adw_action_row_set_activatable_widget(row_fav, fav_btn);
    gtk_list_box_row_set_activatable(row_fav, 1);
    g_signal_connect_data(row_fav, "activated", (BloodGCallback)on_pref_favorites, NULL, NULL, 0);
    gtk_widget_set_visible(row_fav, 1);
    p->row_fav = row_fav;
    adw_preferences_group_add(g2, row_fav);
    adw_preferences_page_add(page, g2);
    adw_preferences_dialog_add(dlg, page);

    adw_dialog_set_content_width(dlg, 360);
    g_rdx_prefs = p;
    p->dialog = dlg;
    g_rdx_dialog = dlg;
    g_rdx_dialog_kind = 5;
    g_signal_connect_data(dlg, "closed", (BloodGCallback)on_rdx_dialog_closed, NULL, NULL, 0);
    adw_dialog_present(dlg, win);
    g_object_unref(dlg);
    rdx_prefs_update(data);
}

static void rdx_prefs_cleanup(void) {
    if (g_rdx_prefs_win && g_rdx_prefs_old_w > 0 && g_rdx_prefs_old_h > 0) {
        g_rdx_restore_win = g_rdx_prefs_win;
        g_rdx_restore_w = g_rdx_prefs_old_w;
        g_rdx_restore_h = g_rdx_prefs_old_h;
        g_timeout_add(300u, rdx_restore_win_cb, NULL);
    }
    g_rdx_prefs_win = NULL;
    g_rdx_prefs_old_w = 0;
    g_rdx_prefs_old_h = 0;
    g_rdx_prefs_swing = 0;
    if (g_rdx_prefs) {
        free(g_rdx_prefs);
        g_rdx_prefs = NULL;
    }
}
