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
extern void *gtk_settings_get_default(void);
extern void gtk_init(void);
extern void g_object_set(void *object, const char *property, ...);

void blood_radix_pin_decorations(void) {
    gtk_init();
    void *settings = gtk_settings_get_default();
    if (settings) g_object_set(settings, "gtk-decoration-layout", ":close", NULL);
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
    GSList *list = gtk_window_list_toplevels();
    for (GSList *it = list; it != NULL; it = it->next) {
        if (it->data && gtk_is_window(it->data)) {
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
