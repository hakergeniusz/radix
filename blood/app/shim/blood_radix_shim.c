// Headerless C23 shim for Radix: window width, single-instance D-Bus check,
// and non-blocking background HTTP rate fetch via GIO with an 8s timeout.
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <time.h>
#include <curl/curl.h>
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
extern void gtk_window_close(void *window);
extern int g_spawn_async(const char *working_directory, char **argv, char **envp,
    int flags, void (*child_setup)(void *), void *user_data, int *child_pid, GError **error);
extern char **environ;

extern void gtk_editable_insert_text(void *editable, const char *new_text, int new_text_length, int *position);
extern void gtk_editable_delete_text(void *editable, int start_pos, int end_pos);
extern int gtk_editable_get_position(void *editable);
extern void gtk_editable_set_position(void *editable, int position);
extern int gtk_editable_get_selection_bounds(void *editable, int *start_pos, int *end_pos);
extern void gtk_editable_select_region(void *editable, int start_pos, int end_pos);
extern int gtk_widget_has_focus(void *widget);
extern void *gtk_widget_get_parent(void *widget);
extern void *gtk_root_get_focus(void *root);
extern void gtk_widget_grab_focus(void *widget);
extern void *gtk_entry_new(void);
extern void gtk_entry_set_placeholder_text(void *entry, const char *text);
extern void gtk_editable_set_max_width_chars(void *editable, int n_chars);
extern int gtk_list_box_row_get_index(void *row);
extern void gtk_widget_set_tooltip_text(void *widget, const char *text);
extern void *gtk_button_new_with_label(const char *label);
extern void *gtk_switch_new(void);
extern void gtk_switch_set_active(void *sw, int active);
extern int gtk_switch_get_active(void *sw);
extern void gtk_widget_set_vexpand(void *widget, int expand);
extern void gtk_widget_set_halign(void *widget, int align);
extern void gtk_list_box_set_selection_mode(void *box, int mode);
extern void gtk_label_set_wrap(void *label, int wrap);
extern void *gtk_event_controller_key_new(void);
extern void gtk_widget_add_controller(void *widget, void *controller);
extern void gtk_event_controller_set_propagation_phase(void *controller, int phase);
extern void *adw_dialog_new(void);
extern void adw_dialog_set_child(void *self, void *child);
extern void *adw_navigation_page_new(void *child, const char *title);
extern void adw_preferences_dialog_push_subpage(void *self, void *page);
extern void *adw_header_bar_new(void);
extern void adw_header_bar_set_title_widget(void *self, void *widget);
extern void *gtk_box_new(int orientation, int spacing);
extern void gtk_box_append(void *box, void *child);
extern void *gtk_label_new(const char *text);
extern void gtk_label_set_text(void *label, const char *text);
extern void gtk_label_set_xalign(void *label, float xalign);
extern void gtk_label_set_ellipsize(void *label, int mode);
extern void gtk_label_set_max_width_chars(void *label, int n_chars);
extern void gtk_widget_set_hexpand(void *widget, int expand);
extern void gtk_widget_set_visible(void *widget, int visible);
extern void gtk_widget_set_size_request(void *widget, int w, int h);
extern void gtk_widget_set_margin_start(void *widget, int margin);
extern void gtk_widget_set_margin_end(void *widget, int margin);
extern void gtk_widget_set_margin_top(void *widget, int margin);
extern void gtk_widget_set_margin_bottom(void *widget, int margin);
extern void gtk_widget_add_css_class(void *widget, const char *css_class);
extern void gtk_widget_set_can_focus(void *widget, int can_focus);
static void rdx_refocus_entry_later(void);
extern void *gtk_list_box_new(void);
extern void gtk_list_box_append(void *box, void *row);
extern void gtk_list_box_remove(void *box, void *row);
extern void *gtk_list_box_row_new(void);
extern void gtk_list_box_row_set_child(void *row, void *child);
extern void *gtk_scrolled_window_new(void);
extern void gtk_scrolled_window_set_child(void *sw, void *child);
extern void gtk_scrolled_window_set_policy(void *sw, int hpolicy, int vpolicy);
extern void *gtk_search_entry_new(void);
extern void gtk_search_entry_set_placeholder_text(void *entry, const char *text);
extern void *gtk_image_new_from_icon_name(const char *icon_name);
extern void *g_object_set_data_full(void *object, const char *key, void *data, void (*destroy)(void *));
extern void *g_object_set_data(void *object, const char *key, void *data);
extern void *g_object_get_data(void *object, const char *key);
extern char *g_strdup(const char *str);
extern void g_free(void *mem);

extern char *getenv(const char *name);
extern long readlink(const char *path, char *buf, size_t bufsiz);

static char g_rdx_pick_pending[512] = "";
static int32_t g_rdx_pick_pending_set = 0;
static char g_rdx_fav_pending[96] = "";
static int32_t g_rdx_fav_pending_set = 0;
static char g_rdx_formula_pending[2048] = "";
static int32_t g_rdx_formula_pending_set = 0;

int64_t blood_radix_take_pick_payload(uint8_t *out, size_t cap) {
    if (!g_rdx_pick_pending_set || !out) return -1;
    size_t n = strlen(g_rdx_pick_pending);
    if (n > cap) n = cap;
    memcpy(out, g_rdx_pick_pending, n);
    g_rdx_pick_pending_set = 0;
    g_rdx_pick_pending[0] = '\0';
    return (int64_t)n;
}

int64_t blood_radix_take_fav_toggle(uint8_t *out, size_t cap) {
    if (!g_rdx_fav_pending_set || !out) return -1;
    size_t n = strlen(g_rdx_fav_pending);
    if (n > cap) n = cap;
    memcpy(out, g_rdx_fav_pending, n);
    g_rdx_fav_pending_set = 0;
    g_rdx_fav_pending[0] = '\0';
    return (int64_t)n;
}

int64_t blood_radix_take_formula_payload(uint8_t *out, size_t cap) {
    if (!g_rdx_formula_pending_set || !out) return -1;
    size_t n = strlen(g_rdx_formula_pending);
    if (n > cap) n = cap;
    memcpy(out, g_rdx_formula_pending, n);
    g_rdx_formula_pending_set = 0;
    g_rdx_formula_pending[0] = '\0';
    return (int64_t)n;
}

extern void *gtk_css_provider_new(void);
extern void gtk_css_provider_load_from_string(void *provider, const char *css);
extern void gtk_style_context_add_provider_for_display(void *display, void *provider, unsigned int priority);
extern void *gdk_display_get_default(void);
extern void *adw_style_manager_get_for_display(void *display);
extern int adw_style_manager_get_dark(void *sm);
extern void *gtk_widget_get_parent(void *widget);
extern void gtk_widget_unparent(void *widget);
extern unsigned long g_type_from_name(const char *name);
extern int g_type_check_instance_is_a(void *instance, unsigned long type);
extern void *adw_header_bar_get_title_widget(void *hb);
extern void adw_header_bar_set_title_widget(void *hb, void *widget);
extern void gtk_menu_button_set_child(void *menu_button, void *child);
extern void gtk_label_set_text(void *label, const char *text);
extern void *gtk_image_new_from_icon_name(const char *icon_name);
extern void gtk_widget_add_css_class(void *widget, const char *css_class);
static void rdx_install_css(void);
static void rdx_refocus_mode_later(void);
static void rdx_history_ellipsize_rec(void *w, int maxchars);

void blood_radix_pin_decorations(void) {
    gtk_init();
    rdx_install_css();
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

static void *rdx_find_root(void **main_btn, void **mode_btn);
static void rdx_split_lines(const char *text, char **lines, int max_lines, char *buf, size_t cap);

void blood_radix_set_width(int32_t width) {
    if (width <= 0) return;
    if (!gtk_is_initialized()) return;
    // Resize the calculator window specifically: the Help window is a second
    // toplevel and must keep its own 700x560 geometry.
    void *main_btn = NULL;
    void *mode_btn = NULL;
    void *win = rdx_find_root(&main_btn, &mode_btn);
    if (win) {
        gtk_window_set_default_size((GtkWindow *)win, width, 615);
        return;
    }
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
static volatile int32_t g_fetch_len = 0;
static volatile int32_t g_fetch_state = 0; // 0 idle, 1 running, 2 ready, 3 failed
static int g_curl_ready = 0;

static size_t fetch_write_cb(char *ptr, size_t size, size_t nmemb, void *userdata) {
    (void)userdata;
    size_t n = size * nmemb;
    int32_t cur = g_fetch_len;
    if (cur < 0 || (size_t)cur + n > FETCH_CAP) return 0u;
    memcpy(g_fetch_buf + (size_t)cur, ptr, n);
    g_fetch_len = cur + (int32_t)n;
    return n;
}

static void *fetch_worker(void *arg) {
    char *url = (char *)arg;
    CURL *curl = curl_easy_init();
    if (!curl) {
        free(url);
        __atomic_store_n(&g_fetch_state, 3, __ATOMIC_RELEASE);
        return NULL;
    }
    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_FAILONERROR, 1L);
    curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L);
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 6L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 8L);
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "Radix/51.0");
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, fetch_write_cb);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, NULL);
    g_fetch_len = 0;
    CURLcode rc = curl_easy_perform(curl);
    if (rc == CURLE_OK && g_fetch_len > 0) {
        __atomic_store_n(&g_fetch_state, 2, __ATOMIC_RELEASE);
    } else {
        __atomic_store_n(&g_fetch_state, 3, __ATOMIC_RELEASE);
    }
    curl_easy_cleanup(curl);
    free(url);
    return NULL;
}

// Returns 1 if a new fetch was started, 0 if one is already running/ready.
// A previous failed fetch (state 3) is cleared so a retry can start.
int32_t blood_radix_start_fetch(const char *url) {
    int32_t prev = __atomic_load_n(&g_fetch_state, __ATOMIC_ACQUIRE);
    if (prev == 3) {
        __atomic_store_n(&g_fetch_state, 0, __ATOMIC_RELEASE);
    }
    int32_t expected = 0;
    if (!__atomic_compare_exchange_n(&g_fetch_state, &expected, 1, false,
                                     __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) {
        return 0;
    }
    g_fetch_len = 0;
    if (!url || !*url) { __atomic_store_n(&g_fetch_state, 3, __ATOMIC_RELEASE); return 0; }
    if (!g_curl_ready) {
        curl_global_init(CURL_GLOBAL_DEFAULT);
        g_curl_ready = 1;
    }
    size_t n = strlen(url) + 1u;
    char *copy = (char *)malloc(n);
    if (!copy) { __atomic_store_n(&g_fetch_state, 3, __ATOMIC_RELEASE); return 0; }
    memcpy(copy, url, n);
    pthread_t tid;
    if (pthread_create(&tid, NULL, fetch_worker, copy) != 0) {
        free(copy);
        __atomic_store_n(&g_fetch_state, 3, __ATOMIC_RELEASE);
        return 0;
    }
    pthread_detach(tid);
    return 1;
}

int32_t blood_radix_start_rates_fetch(void) {
    return blood_radix_start_fetch("https://open.er-api.com/v6/latest/USD");
}

int64_t blood_radix_now_unix(void) {
    return (int64_t)time(NULL);
}

// 0 idle, 1 running, 2 ready, 3 failed.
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
static void *g_rdx_conv_cat_action = NULL;
static char g_rdx_cached_labels[4096] = "";
static int32_t g_rdx_cached_history = -1;
static void *g_rdx_cached_main_btn = NULL;
static void *g_rdx_cached_mode_btn = NULL;
static int32_t g_rdx_mode = 0;
static int32_t g_rdx_super_mode = 0;
static int32_t g_rdx_sub_mode = 0;
static void *g_rdx_mode_title_lbl = NULL;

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
static void on_rdx_conv_cat_activate(void *action, void *param, void *data) {
    (void)data;
    if (!param) return;
    const char *key = g_variant_get_string(param, NULL);
    if (!key) return;
    rdx_set_action_state(action, key);
    rdx_forward_prefix("conv-cat-", key);
}

static void rdx_ensure_actions(void *app) {
    if (!app) return;
    if (g_rdx_app == app && g_rdx_mode_action) return;
    g_rdx_app = app;
    void *mode_type = (void *)g_variant_get_type(g_variant_new_string("basic"));
    g_rdx_mode_action = g_simple_action_new_stateful("radix-mode", mode_type, g_variant_new_string("basic"));
    g_rdx_fmt_action = g_simple_action_new_stateful("radix-result-format", mode_type, g_variant_new_string("automatic"));
    g_rdx_theme_action = g_simple_action_new_stateful("radix-theme", mode_type, g_variant_new_string("system"));
    g_rdx_conv_cat_action = g_simple_action_new_stateful("radix-conv-cat", mode_type, g_variant_new_string("0"));
    g_signal_connect_data(g_rdx_mode_action, "activate", (BloodGCallback)on_rdx_mode_activate, NULL, NULL, 0);
    g_signal_connect_data(g_rdx_fmt_action, "activate", (BloodGCallback)on_rdx_format_activate, NULL, NULL, 0);
    g_signal_connect_data(g_rdx_theme_action, "activate", (BloodGCallback)on_rdx_theme_activate, NULL, NULL, 0);
    g_signal_connect_data(g_rdx_conv_cat_action, "activate", (BloodGCallback)on_rdx_conv_cat_activate, NULL, NULL, 0);
    g_action_map_add_action(app, g_rdx_mode_action);
    g_action_map_add_action(app, g_rdx_fmt_action);
    g_action_map_add_action(app, g_rdx_theme_action);
    g_action_map_add_action(app, g_rdx_conv_cat_action);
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


static const char *rdx_css_text(int dark) {
    const char *card = dark ? "#3d3d41" : "#ffffff";
    const char *strip = dark ? "#333337" : "#f2f2f3";
    const char *btn = dark ? "#38383b" : "#e6e6e7";
    const char *digit = dark ? "#4e4e51" : "#d2d2d4";
    const char *dim = dark ? "#7e7e81" : "#8d8d92";
    const char *err = dark ? "#ff8787" : "#c30000";
    const char *hover = dark ? "#444448" : "#c8c8ca";
    const char *press = dark ? "#4e4e52" : "#b4b4b7";
    const char *sep = dark ? "rgba(0,0,0,0.36)" : "rgba(0,0,0,0.15)";
    const char *inv_fg = dark ? "#f08aba" : "#c2478a";
    const char *pane = dark ? "#323236" : "#e9e9eb";
    const char *hdr = dark ? "#2e2e32" : "#ffffff";
    const char *hdr_sep = dark ? "rgba(0,0,0,0.36)" : "rgba(0,0,0,0.12)";
    static char buf[16384];
    snprintf(buf, sizeof buf,
        "@define-color error_color %s;\n"
        ".main-header { background: %s; box-shadow: none; border-bottom: 1px solid %s; }\n"
        ".title-mode-btn label { font-weight: 700; font-size: 15px; }\n"
        ".display-card { background: %s; border-radius: 12px; padding: 0; }\n"
        ".display-card.flush { border-radius: 0; }\n"
        ".display-card.flush .entry-strip { border-radius: 0; }\n"
        ".entry-strip { background: %s; border: none; border-radius: 0 0 12px 12px; padding: 0; }\n"
        ".entry-strip entry, .entry-strip entry.entry-text { background: transparent; color: inherit; border: none; box-shadow: none; outline: none; padding: 8px 14px; font-size: 19px; font-weight: 400; min-height: 0; }\n"
        ".entry-strip entry:focus, .entry-strip entry:focus-visible, .entry-strip entry:focus-within { box-shadow: none; outline: none; border: none; }\n"
        ".entry-text { font-size: 19px; font-weight: 400; padding: 8px 14px; }\n"
        ".entry-back { margin-top: 3px; margin-right: 12px; }\n"
        ".radix-line { color: %s; font-size: 13px; padding: 0 14px; min-height: 28px; }\n"
        ".history-scroll, .history-list { background: transparent; }\n"
        ".history-list.has-rows { border-bottom: 1px solid %s; }\n"
        ".history-list row { background: transparent; border-top: 1px solid %s; padding: 0; min-height: 0; }\n"
        ".history-list row:hover { background: alpha(currentColor, 0.05); }\n"
        ".history-list row:selected { background: alpha(currentColor, 0.08); }\n"
        ".history-list row:focus, .history-list row:focus-visible { outline: none; box-shadow: none; }\n"
        ".history-row { padding: 7px 20px; }\n"
        ".history-echo { font-size: 19px; }\n"
        ".history-eq { font-size: 14px; color: %s; }\n"
        ".history-result { font-size: 19px; font-weight: 700; }\n"
        ".result-text { font-size: 17px; font-weight: 700; padding: 0 12px 6px 12px; }\n"
        ".status-line { padding: 2px 12px; }\n"
        ".radix-btn { background: %s; border-radius: 7px; font-size: 15px; padding: 0; min-height: 0; transition: background-color 150ms ease-out, background-image 150ms ease-out; }\n"
        "menubutton.radix-btn > button { padding: 0; min-width: 0; min-height: 0; }\n"
        ".radix-btn:hover { background: %s; }\n"
        ".radix-btn:active { background: %s; }\n"
        ".radix-btn.digit { background: %s; font-size: 17px; font-weight: 700; }\n"
        ".radix-btn.digit:hover { background-image: linear-gradient(alpha(white,0.06), alpha(white,0.06)); }\n"
        ".radix-btn.digit:active { background-image: linear-gradient(alpha(black,0.13), alpha(black,0.13)); }\n"
        ".radix-btn.equals { background: @accent_bg_color; color: @accent_fg_color; font-size: 17px; font-weight: 700; }\n"
        ".radix-btn.equals:hover { background-image: linear-gradient(alpha(black,0.10), alpha(black,0.10)); }\n"
        ".radix-btn.equals:active { background-image: linear-gradient(alpha(black,0.20), alpha(black,0.20)); }\n"
        ".radix-btn.inverse-toggle { background: %s; color: %s; border-radius: 6px; font-size: 15px; padding: 0; min-width: 62px; min-height: 40px; }\n"
        ".radix-btn.inverse-toggle:hover { background-image: linear-gradient(alpha(white,0.06), alpha(white,0.06)); }\n"
        ".radix-btn.inverse-toggle:checked { background: @accent_bg_color; color: @accent_fg_color; }\n"
        ".radix-btn.formula { font-size: 15px; }\n"
        ".radix-fx-btn, .radix-vars-btn { background: %s; }\n"
        ".radix-fx-btn:hover, .radix-vars-btn:hover { background: %s; }\n"
        ".radix-btn.empty-slot { opacity: 0.35; }\n"
        ".radix-btn.bold-label { font-weight: 700; }\n"
        ".bit-panel { padding: 12px 19px 13px 19px; border-top: 1px solid %s; }\n"
        ".bit-cell { font-weight: 700; font-size: 11px; min-width: 11px; min-height: 0; padding: 0; margin: 0; border: none; background: transparent; box-shadow: none; }\n"
        ".bit-cell:hover { background: alpha(currentColor, 0.08); }\n"
        ".bit-index { color: %s; font-size: 11px; }\n"
        ".conv-pane { background: %s; }\n"
        ".conv-value { font-size: 26px; font-weight: 700; padding: 0; }\n"
        "entry.conv-value { background: transparent; border: none; box-shadow: none; outline: none; padding: 0 0 8px 0; min-height: 0; font-size: 26px; font-weight: 700; }\n"
        ".conv-target { color: inherit; }\n"
        "button.conv-select { background: none; border: none; box-shadow: none; outline: none; padding: 2px 4px; min-height: 0; border-radius: 6px; }\n"
        "button.conv-select:hover { background: alpha(currentColor, 0.07); }\n"
        "button.conv-select > label { font-size: 15px; font-weight: 700; }\n"
        ".conv-pane-title { font-weight: 700; }\n"
        ".about-name { font-size: 26px; font-weight: 700; }\n"
        ".fx-category { margin-top: 8px; font-weight: 700; }\n"
        ".help-header { margin-top: 10px; }\n"
        ".fx-row { min-height: 32px; }\n"
        ".help-topic { padding: 4px 2px; }\n"
        "entry.error-entry, entry.error-entry > text { color: #c30000; }\n"
        "entry.error-entry > text > selection, entry.error-entry > text > selection:focus-within { background-color: #f6bbbe; color: #c30000; }\n"
        ".error-message { color: %s; font-size: 12px; }\n",
        err, hdr, hdr_sep, card, strip, dim, sep, sep, dim, btn, hover, press, digit, btn, inv_fg, dark ? "#4c4c4f" : "#d4d4d5", hover, sep, dim, pane, err);
    return buf;
}

static void *g_rdx_css_provider = NULL;
static int g_rdx_css_hooked = 0;

static void rdx_css_apply(void) {
    if (!g_rdx_css_provider) return;
    void *display = gdk_display_get_default();
    if (!display) return;
    int dark = 0;
    void *sm = adw_style_manager_get_for_display(display);
    if (sm) dark = adw_style_manager_get_dark(sm);
    gtk_css_provider_load_from_string(g_rdx_css_provider, rdx_css_text(dark));
}

static void on_rdx_style_dark(void *sm, void *pspec, void *data) {
    (void)pspec;
    (void)data;
    int dark = sm ? adw_style_manager_get_dark(sm) : 0;
    if (g_rdx_css_provider) {
        gtk_css_provider_load_from_string(g_rdx_css_provider, rdx_css_text(dark));
    }
}

static void rdx_apply_header_title(const char *text, int32_t mode) {
    if (!g_rdx_mode_title_lbl || !text || !*text) return;
    char buf[4096];
    char *L[24];
    rdx_split_lines(text, L, 24, buf, sizeof buf);
    int idx = 11 + ((mode >= 0 && mode <= 5) ? (int)mode : 0);
    if (idx >= 0 && idx < 24) gtk_label_set_text(g_rdx_mode_title_lbl, L[idx]);
}

static void *rdx_find_ancestor_type(void *w, const char *type_name) {
    unsigned long t = g_type_from_name(type_name);
    if (!t) return NULL;
    void *cur = w;
    while (cur) {
        if (g_type_check_instance_is_a(cur, t)) return cur;
        cur = gtk_widget_get_parent(cur);
    }
    return NULL;
}

static void rdx_patch_header(void *mode_btn, const char *text, int32_t mode) {
    if (!mode_btn) return;
    if (!g_rdx_mode_title_lbl) {
        void *hb = rdx_find_ancestor_type(mode_btn, "AdwHeaderBar");
        if (!hb) return;
        void *lbl = gtk_label_new("Basic");
        if (!lbl) return;
        g_rdx_mode_title_lbl = lbl;
        void *box = gtk_box_new(0, 4);
        gtk_box_append(box, lbl);
        void *chev = gtk_image_new_from_icon_name("pan-down-symbolic");
        gtk_box_append(box, chev);
        gtk_widget_set_visible(box, 1);
        gtk_widget_set_visible(lbl, 1);
        gtk_widget_set_visible(chev, 1);
        gtk_menu_button_set_child(mode_btn, box);
        gtk_widget_add_css_class(mode_btn, "flat");
        gtk_widget_add_css_class(mode_btn, "title-mode-btn");
        gtk_widget_add_css_class(hb, "main-header");
        gtk_widget_unparent(mode_btn);
        adw_header_bar_set_title_widget(hb, mode_btn);
        gtk_widget_set_visible(mode_btn, 1);
    }
    rdx_apply_header_title(text, mode);
}

static void rdx_install_css(void) {
    if (!gtk_is_initialized()) return;
    void *display = gdk_display_get_default();
    if (!display) return;
    if (!g_rdx_css_provider) {
        g_rdx_css_provider = gtk_css_provider_new();
        if (!g_rdx_css_provider) return;
        gtk_style_context_add_provider_for_display(display, g_rdx_css_provider, 700u);
    }
    if (!g_rdx_css_hooked) {
        void *sm = adw_style_manager_get_for_display(display);
        if (sm) {
            g_signal_connect_data(sm, "notify::dark", (BloodGCallback)on_rdx_style_dark, NULL, NULL, 0);
            g_rdx_css_hooked = 1;
        }
    }
    rdx_css_apply();
}

static void rdx_disable_history_focus(void *root) {
    if (!root) return;
    void *list = rdx_find_class(root, "history-list");
    if (list) gtk_widget_set_can_focus(list, 0);
}

static void on_rdx_history_row_activated(void *list, void *row, void *data) {
    (void)list;
    (void)data;
    if (!row) return;
    int idx = gtk_list_box_row_get_index(row);
    if (idx < 0) return;
    char name[64];
    snprintf(name, sizeof name, "hist-row-%d", idx);
    if (g_rdx_app) g_action_group_activate_action(g_rdx_app, name, NULL);
}

static void rdx_history_ellipsize_rec(void *w, int maxchars) {
    if (!w) return;
    if (gtk_widget_has_css_class(w, "history-result")) {
        gtk_label_set_ellipsize(w, 3); // PANGO_ELLIPSIZE_END
        gtk_label_set_max_width_chars(w, maxchars);
    }
    void *child = gtk_widget_get_first_child(w);
    while (child) {
        rdx_history_ellipsize_rec(child, maxchars);
        child = gtk_widget_get_next_sibling(child);
    }
}

static void rdx_history_attach(void *root) {
    if (!root) return;
    void *list = rdx_find_class(root, "history-list");
    if (!list) return;
    int maxchars = gtk_widget_get_width(root) > 0 && gtk_widget_get_width(root) <= 400 ? 6 : 12;
    rdx_history_ellipsize_rec(list, maxchars);
    if (!g_object_get_data(list, "rdx-hist-hooked")) {
        g_object_set_data(list, "rdx-hist-hooked", (void *)(uintptr_t)1u);
        gtk_list_box_set_activate_on_single_click(list, 1);
        g_signal_connect_data(list, "row-activated",
                              (BloodGCallback)on_rdx_history_row_activated, NULL, NULL, 0);
    }
    void *child = gtk_widget_get_first_child(list);
    while (child) {
        gtk_list_box_row_set_activatable(child, 1);
        child = gtk_widget_get_next_sibling(child);
    }
}

void blood_radix_spawn_new_window(void) {
    if (!gtk_is_initialized()) return;
    char exe[4096];
    ssize_t n = readlink("/proc/self/exe", exe, sizeof exe - 1u);
    if (n <= 0) return;
    exe[n] = '\0';
    char *argv[2] = { exe, NULL };
    int pid = 0;
    (void)g_spawn_async(NULL, argv, environ, 0, NULL, NULL, &pid, NULL);
}

void blood_radix_close_window(void) {
    if (!gtk_is_initialized()) return;
    void *main_btn = NULL;
    void *mode_btn = NULL;
    void *win = rdx_find_root(&main_btn, &mode_btn);
    if (win) gtk_window_close(win);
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

extern void g_menu_item_set_attribute_value(void *item, const char *attribute, void *value);

// Radio mode item bound to the stateful radix-mode action, with a static
// accelerator label. The key bindings themselves are registered by the
// Blood menu model on the matching app.<mode> actions; the "accel" GMenu
// attribute only renders the keycap text (see docs/02 §2).
static void rdx_menu_add_mode_item(void *menu, const char *label, const char *target, const char *accel) {
    void *item = g_menu_item_new(label, NULL);
    g_menu_item_set_action_and_target_value(item, "app.radix-mode", g_variant_new_string(target));
    if (accel && *accel) {
        g_menu_item_set_attribute_value(item, "accel", g_variant_new_string(accel));
    }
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
static void rdx_comp_attach(void);
static void rdx_conv_attach(void);
static void rdx_history_autoscroll(void *root);
extern void *gtk_scrolled_window_get_vadjustment(void *sw);
extern double gtk_adjustment_get_upper(void *adj);
extern void gtk_adjustment_set_value(void *adj, double value);
static void rdx_history_scroll_top(void *root) {
    if (!root) return;
    void *sw = rdx_find_class(root, "history-scroll");
    void *adj = sw ? gtk_scrolled_window_get_vadjustment(sw) : NULL;
    if (adj) gtk_adjustment_set_value(adj, 0.0);
}

static char g_rdx_pending_labels[4096] = "";
static int32_t g_rdx_pending_mode = 0;
static int32_t g_rdx_pending_format = 0;
static int32_t g_rdx_pending_scheme = 0;
static int32_t g_rdx_pending_history = 1;
static char g_rdx_pending_fx[32768] = "";
static char g_rdx_pending_vars[32768] = "";
static int32_t g_rdx_retry_count = 0;
static unsigned int g_rdx_retry_id = 0;
static int32_t g_rdx_pending_dialog_kind = 0;
static char g_rdx_pending_dialog_data[32768] = "";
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
    rdx_install_css();
    int32_t mode_changed = (g_rdx_mode != mode);
    g_rdx_mode = mode;
    if (!gtk_is_initialized()) return;
    void *main_btn = NULL;
    void *mode_btn = NULL;
    void *win = rdx_find_root(&main_btn, &mode_btn);
    if (!win) {
        rdx_schedule_ui_retry(text, mode, format, scheme, has_history, fx_data, vars_data);
        return;
    }
    g_rdx_retry_count = 0;
    rdx_disable_history_focus(win);
    if (mode_btn) rdx_patch_header(mode_btn, text, mode);
    if (mode_changed && g_rdx_mode_title_lbl) rdx_apply_header_title(text, mode);
    if (mode_changed) rdx_refocus_mode_later();
    // Reference apply_mode_chrome: a mode switch resets the history scroll to
    // the top (only new rows auto-scroll to the bottom).
    if (mode_changed) rdx_history_scroll_top(win);
    void *app = gtk_window_get_application(win);
    if (!app) return;
    rdx_ensure_actions(app);
    rdx_history_attach(win);
    rdx_apply_pickers(win, fx_data, vars_data);
    rdx_comp_attach();
    rdx_conv_attach();
    rdx_history_autoscroll(win);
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
    if (g_rdx_mode_title_lbl) {
        int tmode = (mode >= 0 && mode <= 5) ? (int)mode : 0;
        gtk_label_set_text(g_rdx_mode_title_lbl, L[11 + tmode]);
    }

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
        // Reference order (docs/02 §2, dialog-mode-menu screenshot):
        // Basic, Advanced, Financial, Programming, Keyboard, Conversion.
        // Blood label slots L[11..16] are Basic, Advanced, Financial,
        // Programming, Conversion, Keyboard, so Keyboard/Conversion swap here.
        rdx_menu_add_mode_item(menu, L[11], "basic", "<Control><Alt>b");
        rdx_menu_add_mode_item(menu, L[12], "advanced", "<Control><Alt>a");
        rdx_menu_add_mode_item(menu, L[13], "financial", "<Control><Alt>f");
        rdx_menu_add_mode_item(menu, L[14], "programming", "<Control><Alt>p");
        rdx_menu_add_mode_item(menu, L[16], "keyboard", "<Control><Alt>k");
        rdx_menu_add_mode_item(menu, L[15], "conversion", "<Control><Alt>c");
        gtk_menu_button_set_menu_model(mode_btn, menu);
        g_object_unref(menu);
    }
}

static void *g_rdx_dialog = NULL;
static int32_t g_rdx_dialog_kind = 0;
static void on_rdx_dialog_closed(void *dialog, void *data);
static void rdx_prefs_cleanup(void);
static void rdx_prefs_build_and_present(void *win, const char *data);
static void rdx_prefs_update(const char *data);
extern void adw_dialog_set_title(void *self, const char *title);
extern void adw_dialog_set_content_width(void *self, int width);

static void on_rates_refresh_clicked(void *btn, void *data) {
    (void)btn;
    (void)data;
    if (g_rdx_app) g_action_group_activate_action(g_rdx_app, "rates-refresh", NULL);
}

static void rdx_rates_dialog_present(void *win, const char *data) {
    void *dlg = adw_dialog_new();
    if (!dlg) return;
    g_object_ref_sink(dlg);
    char buf[4096];
    char *L[16];
    rdx_split_lines(data ? data : "", L, 16, buf, sizeof buf);
    const char *title = "Exchange Rate Details";
    const char *unit1 = "";
    const char *unit2 = "";
    const char *updated = "";
    const char *source = "";
    const char *refresh_lbl = "Refresh Rates";
    for (int i = 0; i < 16 && L[i][0] != '\0'; i++) {
        if (L[i][0] == 'T' && L[i][1] == '\t') title = L[i] + 2;
        else if (L[i][0] == 'U' && L[i][1] == '\t') unit1 = L[i] + 2;
        else if (L[i][0] == 'V' && L[i][1] == '\t') unit2 = L[i] + 2;
        else if (L[i][0] == 'D' && L[i][1] == '\t') updated = L[i] + 2;
        else if (L[i][0] == 'S' && L[i][1] == '\t') source = L[i] + 2;
        else if (L[i][0] == 'R' && L[i][1] == '\t') refresh_lbl = L[i] + 2;
    }
    adw_dialog_set_title(dlg, title);
    adw_dialog_set_content_width(dlg, 330);
    void *vbox = gtk_box_new(1, 12);
    gtk_widget_set_margin_top(vbox, 16);
    gtk_widget_set_margin_bottom(vbox, 16);
    gtk_widget_set_margin_start(vbox, 16);
    gtk_widget_set_margin_end(vbox, 16);
    const char *units[2] = { unit1, unit2 };
    for (int u = 0; u < 2; u++) {
        if (!units[u] || !*units[u]) continue;
        void *card = gtk_box_new(1, 4);
        gtk_widget_add_css_class(card, "card");
        gtk_widget_set_margin_top(card, 8);
        gtk_widget_set_margin_bottom(card, 8);
        gtk_widget_set_margin_start(card, 8);
        gtk_widget_set_margin_end(card, 8);
        void *heading = gtk_label_new(units[u]);
        gtk_label_set_xalign(heading, 0.0f);
        gtk_widget_add_css_class(heading, "heading");
        gtk_box_append(card, heading);
        void *upd = gtk_label_new(updated);
        gtk_label_set_xalign(upd, 0.0f);
        gtk_box_append(card, upd);
        void *src = gtk_label_new(source);
        gtk_label_set_xalign(src, 0.0f);
        gtk_label_set_wrap(src, 1);
        gtk_widget_add_css_class(src, "dim-label");
        gtk_box_append(card, src);
        gtk_widget_set_visible(card, 1);
        gtk_box_append(vbox, card);
    }
    void *refresh = gtk_button_new_with_label(refresh_lbl);
    gtk_widget_add_css_class(refresh, "suggested-action");
    g_signal_connect_data(refresh, "clicked", (BloodGCallback)on_rates_refresh_clicked, NULL, NULL, 0);
    gtk_widget_set_visible(refresh, 1);
    gtk_box_append(vbox, refresh);
    adw_dialog_set_child(dlg, vbox);
    g_signal_connect_data(dlg, "closed", (BloodGCallback)on_rdx_dialog_closed, NULL, NULL, 0);
    g_rdx_dialog = dlg;
    g_rdx_dialog_kind = 6;
    adw_dialog_present(dlg, win);
    g_object_unref(dlg);
}

static void on_rdx_dialog_closed(void *dialog, void *data) {
    (void)dialog;
    (void)data;
    g_rdx_dialog = NULL;
    int32_t closed_kind = g_rdx_dialog_kind;
    g_rdx_dialog_kind = 0;
    if (closed_kind == 5) rdx_prefs_cleanup();
    if (g_rdx_app) g_action_group_activate_action(g_rdx_app, "dialog-closed", NULL);
}

// ---------------------------------------------------------------------------
// Financial formula sheet (kind 1) and Insert Character Code sheet (kind 2),
// plus the standalone Help window (kind 7). These mirror src/dialogs.rs.
// ---------------------------------------------------------------------------
extern const char *gtk_editable_get_text(void *editable);
extern void gtk_editable_set_text(void *editable, const char *text);
extern void gtk_entry_set_max_length(void *entry, int max);
extern void gtk_editable_set_width_chars(void *editable, int n_chars);
extern void *gtk_drop_down_new_from_strings(const char * const *strings);
extern void gtk_list_box_row_set_selectable(void *row, int selectable);
extern void *adw_window_new(void);
extern void adw_window_set_content(void *window, void *content);
extern void gtk_window_set_title(void *window, const char *title);
extern void gtk_window_set_transient_for(void *window, void *parent);
extern void gtk_window_present(void *window);

static void rdx_copy_field(const char *line, size_t len, int want, char *out, size_t cap);
static void rdx_lower_copy(const char *src, char *dst, size_t cap);
static void rdx_insert_into_entry(const char *text);

#define RDX_FORM_MAX_FIELDS 6
static void *g_rdx_form_entries[RDX_FORM_MAX_FIELDS];
static int g_rdx_form_n = 0;
static void *g_rdx_form_error = NULL;
static char g_rdx_form_id[24] = "";

static void rdx_formula_update(const char *data) {
    if (!g_rdx_form_error || !data) return;
    size_t total = strlen(data);
    size_t start = 0u;
    char emsg[300] = "";
    while (start <= total) {
        size_t end = start;
        while (end < total && data[end] != '\n') end++;
        if (end > start && data[start] == 'E' && data[start + 1] == '\t') {
            size_t n = end - (start + 2u);
            if (n >= sizeof emsg) n = sizeof emsg - 1u;
            memcpy(emsg, data + start + 2u, n);
            emsg[n] = '\0';
            break;
        }
        if (end >= total) break;
        start = end + 1u;
    }
    if (emsg[0] != '\0') {
        gtk_label_set_text(g_rdx_form_error, emsg);
        gtk_widget_set_visible(g_rdx_form_error, 1);
    } else {
        gtk_label_set_text(g_rdx_form_error, "");
        gtk_widget_set_visible(g_rdx_form_error, 0);
    }
}

static void on_formula_cancel(void *btn, void *data) {
    (void)btn;
    (void)data;
    if (g_rdx_dialog) adw_dialog_close(g_rdx_dialog);
}

static void on_formula_calculate(void *btn, void *data) {
    (void)btn;
    (void)data;
    if (g_rdx_form_n <= 0 || g_rdx_form_id[0] == '\0') return;
    size_t off = 0u;
    int n = snprintf(g_rdx_formula_pending, sizeof g_rdx_formula_pending, "%s", g_rdx_form_id);
    if (n < 0) return;
    off = (size_t)n;
    for (int i = 0; i < g_rdx_form_n; i++) {
        const char *t = g_rdx_form_entries[i]
            ? gtk_editable_get_text(g_rdx_form_entries[i]) : "";
        if (!t) t = "";
        int w = snprintf(g_rdx_formula_pending + off,
                         sizeof g_rdx_formula_pending - off, "\t%s", t);
        if (w < 0 || (size_t)w >= sizeof g_rdx_formula_pending - off) break;
        off += (size_t)w;
    }
    g_rdx_formula_pending_set = 1;
    if (g_rdx_app) g_action_group_activate_action(g_rdx_app, "formula-submit", NULL);
}

static void rdx_formula_present(void *win, const char *data) {
    char id[24] = "";
    char title[160] = "Formula";
    char desc[600] = "";
    char err[300] = "";
    char cancel[48] = "Cancel";
    char calculate[48] = "Calculate";
    char fields[RDX_FORM_MAX_FIELDS][128];
    char values[RDX_FORM_MAX_FIELDS][64];
    for (int i = 0; i < RDX_FORM_MAX_FIELDS; i++) {
        fields[i][0] = '\0';
        values[i][0] = '\0';
    }
    int nf = 0;

    size_t total = strlen(data ? data : "");
    size_t start = 0u;
    while (start <= total) {
        size_t end = start;
        while (end < total && data[end] != '\n') end++;
        if (end > start) {
            const char *line = data + start;
            size_t len = end - start;
            char tag[4];
            rdx_copy_field(line, len, 0, tag, sizeof tag);
            if (strcmp(tag, "I") == 0) {
                rdx_copy_field(line, len, 1, id, sizeof id);
            } else if (strcmp(tag, "T") == 0) {
                rdx_copy_field(line, len, 1, title, sizeof title);
            } else if (strcmp(tag, "D") == 0) {
                rdx_copy_field(line, len, 1, desc, sizeof desc);
            } else if (strcmp(tag, "E") == 0) {
                rdx_copy_field(line, len, 1, err, sizeof err);
            } else if (strcmp(tag, "B") == 0) {
                rdx_copy_field(line, len, 1, cancel, sizeof cancel);
                rdx_copy_field(line, len, 2, calculate, sizeof calculate);
            } else if (strcmp(tag, "F") == 0 && nf < RDX_FORM_MAX_FIELDS) {
                rdx_copy_field(line, len, 1, fields[nf], sizeof fields[nf]);
                nf++;
            }
        }
        if (end >= total) break;
        start = end + 1u;
    }
    // Values are parsed in a second pass so the field count is independent
    // and values line up by wire order.
    int nv = 0;
    start = 0u;
    while (start <= total) {
        size_t end = start;
        while (end < total && data[end] != '\n') end++;
        if (end > start && data[start] == 'V' && data[start + 1] == '\t'
            && nv < RDX_FORM_MAX_FIELDS) {
            rdx_copy_field(data + start, end - start, 1, values[nv], sizeof values[nv]);
            nv++;
        }
        if (end >= total) break;
        start = end + 1u;
    }

    void *dlg = adw_dialog_new();
    g_object_ref_sink(dlg);
    adw_dialog_set_title(dlg, title);
    adw_dialog_set_content_width(dlg, 340);

    void *box = gtk_box_new(1, 12);
    gtk_widget_set_margin_top(box, 18);
    gtk_widget_set_margin_bottom(box, 18);
    gtk_widget_set_margin_start(box, 18);
    gtk_widget_set_margin_end(box, 18);

    void *desc_lbl = gtk_label_new(desc);
    gtk_label_set_wrap(desc_lbl, 1);
    gtk_label_set_xalign(desc_lbl, 0.0f);
    gtk_widget_add_css_class(desc_lbl, "dim-label");
    gtk_box_append(box, desc_lbl);

    g_rdx_form_n = 0;
    for (int i = 0; i < nf; i++) {
        void *row = gtk_box_new(0, 8);
        void *lbl = gtk_label_new(fields[i]);
        gtk_label_set_xalign(lbl, 0.0f);
        gtk_widget_set_hexpand(lbl, 1);
        gtk_box_append(row, lbl);
        void *entry = gtk_entry_new();
        gtk_editable_set_width_chars(entry, 12);
        const char *initial = (i < nv && values[i][0] != '\0') ? values[i] : "0";
        gtk_editable_set_text(entry, initial);
        if (i == 0) {
            gtk_widget_grab_focus(entry);
            gtk_editable_select_region(entry, 0, 1);
        }
        gtk_box_append(row, entry);
        gtk_box_append(box, row);
        if (g_rdx_form_n < RDX_FORM_MAX_FIELDS) {
            g_rdx_form_entries[g_rdx_form_n] = entry;
            g_rdx_form_n++;
        }
    }

    void *error_lbl = gtk_label_new(err);
    gtk_label_set_wrap(error_lbl, 1);
    gtk_label_set_xalign(error_lbl, 0.0f);
    gtk_widget_add_css_class(error_lbl, "error-message");
    gtk_widget_set_visible(error_lbl, err[0] != '\0' ? 1 : 0);
    gtk_box_append(box, error_lbl);
    g_rdx_form_error = error_lbl;
    strncpy(g_rdx_form_id, id, sizeof g_rdx_form_id - 1u);
    g_rdx_form_id[sizeof g_rdx_form_id - 1u] = '\0';

    void *btns = gtk_box_new(0, 8);
    gtk_widget_set_halign(btns, 2); // GTK_ALIGN_END
    void *cancel_btn = gtk_button_new_with_label(cancel);
    void *calc_btn = gtk_button_new_with_label(calculate);
    gtk_widget_add_css_class(calc_btn, "suggested-action");
    g_signal_connect_data(cancel_btn, "clicked", (BloodGCallback)on_formula_cancel, NULL, NULL, 0);
    g_signal_connect_data(calc_btn, "clicked", (BloodGCallback)on_formula_calculate, NULL, NULL, 0);
    gtk_box_append(btns, cancel_btn);
    gtk_box_append(btns, calc_btn);
    gtk_box_append(box, btns);

    adw_dialog_set_child(dlg, box);
    g_signal_connect_data(dlg, "closed", (BloodGCallback)on_rdx_dialog_closed, NULL, NULL, 0);
    g_rdx_dialog = dlg;
    g_rdx_dialog_kind = 1;
    adw_dialog_present(dlg, win);
    g_object_unref(dlg);
}

// ---- Insert Character Code sheet (kind 2) ----
static void *g_rdx_char_entry = NULL;
static uint32_t g_rdx_char_base = 10u;

static void rdx_to_base_c(uint32_t v, uint32_t base, char *out, size_t cap) {
    static const char digits[] = "0123456789ABCDEF";
    if (cap == 0u) return;
    if (base < 2u || base > 16u) base = 10u;
    if (v == 0u) {
        out[0] = '0';
        out[1] = '\0';
        return;
    }
    char tmp[32];
    int n = 0;
    while (v > 0u && n < 31) {
        tmp[n++] = digits[v % base];
        v /= base;
    }
    size_t o = 0u;
    while (n > 0 && o + 1u < cap) out[o++] = tmp[--n];
    out[o] = '\0';
}

static void on_charcode_cancel(void *btn, void *data) {
    (void)btn;
    (void)data;
    if (g_rdx_dialog) adw_dialog_close(g_rdx_dialog);
}

static void on_charcode_insert(void *btn, void *data) {
    (void)btn;
    (void)data;
    if (!g_rdx_char_entry) return;
    const char *txt = gtk_editable_get_text(g_rdx_char_entry);
    if (!txt || txt[0] == '\0') return;
    const unsigned char *p = (const unsigned char *)txt;
    uint32_t cp = 0u;
    int extra = 0;
    if (p[0] < 0x80u) {
        cp = p[0];
    } else if ((p[0] & 0xE0u) == 0xC0u) {
        cp = p[0] & 0x1Fu;
        extra = 1;
    } else if ((p[0] & 0xF0u) == 0xE0u) {
        cp = p[0] & 0x0Fu;
        extra = 2;
    } else if ((p[0] & 0xF8u) == 0xF0u) {
        cp = p[0] & 0x07u;
        extra = 3;
    }
    for (int k = 1; k <= extra && p[k] != 0u; k++) {
        cp = (cp << 6) | (p[k] & 0x3Fu);
    }
    char rendered[32];
    rdx_to_base_c(cp, g_rdx_char_base, rendered, sizeof rendered);
    rdx_insert_into_entry(rendered);
    if (g_rdx_dialog) adw_dialog_close(g_rdx_dialog);
}

static void rdx_charcode_present(void *win, const char *data) {
    char title[128] = "Insert Character Code";
    char character[64] = "Character";
    char convert_to[64] = "Convert to";
    char unicode[96] = "Unicode Code Point";
    char cancel[48] = "Cancel";
    char insert[48] = "Insert";
    uint32_t base = 10u;

    size_t total = strlen(data ? data : "");
    size_t start = 0u;
    while (start <= total) {
        size_t end = start;
        while (end < total && data[end] != '\n') end++;
        if (end > start) {
            const char *line = data + start;
            size_t len = end - start;
            if (data[start] == 'B' && data[start + 1] == '\t') {
                char nb[16];
                rdx_copy_field(line, len, 1, nb, sizeof nb);
                int b = atoi(nb);
                if (b == 2 || b == 8 || b == 16) base = (uint32_t)b;
                else base = 10u;
            } else if (data[start] == 'T' && data[start + 1] == '\t') {
                rdx_copy_field(line, len, 1, title, sizeof title);
            } else if (data[start] == 'C' && data[start + 1] == '\t') {
                rdx_copy_field(line, len, 1, character, sizeof character);
            } else if (data[start] == 'O' && data[start + 1] == '\t') {
                rdx_copy_field(line, len, 1, convert_to, sizeof convert_to);
            } else if (data[start] == 'U' && data[start + 1] == '\t') {
                rdx_copy_field(line, len, 1, unicode, sizeof unicode);
            } else if (data[start] == 'X' && data[start + 1] == '\t') {
                rdx_copy_field(line, len, 1, cancel, sizeof cancel);
            } else if (data[start] == 'N' && data[start + 1] == '\t') {
                rdx_copy_field(line, len, 1, insert, sizeof insert);
            }
        }
        if (end >= total) break;
        start = end + 1u;
    }
    g_rdx_char_base = base;

    void *dlg = adw_dialog_new();
    g_object_ref_sink(dlg);
    adw_dialog_set_title(dlg, title);
    adw_dialog_set_content_width(dlg, 300);

    void *box = gtk_box_new(1, 12);
    gtk_widget_set_margin_top(box, 16);
    gtk_widget_set_margin_bottom(box, 16);
    gtk_widget_set_margin_start(box, 16);
    gtk_widget_set_margin_end(box, 16);

    void *row = gtk_box_new(0, 8);
    void *clbl = gtk_label_new(character);
    gtk_label_set_xalign(clbl, 0.0f);
    gtk_widget_set_hexpand(clbl, 1);
    void *entry = gtk_entry_new();
    gtk_entry_set_max_length(entry, 4);
    gtk_editable_set_width_chars(entry, 4);
    gtk_editable_set_max_width_chars(entry, 4);
    gtk_widget_set_size_request(entry, 48, -1);
    gtk_widget_grab_focus(entry);
    gtk_box_append(row, clbl);
    gtk_box_append(row, entry);
    gtk_box_append(box, row);
    g_rdx_char_entry = entry;

    void *combo_row = gtk_box_new(0, 8);
    void *olbl = gtk_label_new(convert_to);
    gtk_label_set_xalign(olbl, 0.0f);
    gtk_widget_set_hexpand(olbl, 1);
    const char *opts[2] = { unicode, NULL };
    void *combo = gtk_drop_down_new_from_strings(opts);
    gtk_box_append(combo_row, olbl);
    gtk_box_append(combo_row, combo);
    gtk_box_append(box, combo_row);

    void *btns = gtk_box_new(0, 8);
    gtk_widget_set_halign(btns, 2);
    void *cancel_btn = gtk_button_new_with_label(cancel);
    void *insert_btn = gtk_button_new_with_label(insert);
    gtk_widget_add_css_class(insert_btn, "suggested-action");
    g_signal_connect_data(cancel_btn, "clicked", (BloodGCallback)on_charcode_cancel, NULL, NULL, 0);
    g_signal_connect_data(insert_btn, "clicked", (BloodGCallback)on_charcode_insert, NULL, NULL, 0);
    gtk_box_append(btns, cancel_btn);
    gtk_box_append(btns, insert_btn);
    gtk_box_append(box, btns);

    adw_dialog_set_child(dlg, box);
    g_signal_connect_data(dlg, "closed", (BloodGCallback)on_rdx_dialog_closed, NULL, NULL, 0);
    g_rdx_dialog = dlg;
    g_rdx_dialog_kind = 2;
    adw_dialog_present(dlg, win);
    g_object_unref(dlg);
}

// ---- Help window (kind 7): standalone 700x560 searchable window ----
#define RDX_HELP_MAX_TOPICS 24
#define RDX_HELP_MAX_GROUPS 8
typedef struct {
    void *row;
    int group;
    char hay[160];
} RdxHelpTopic;
static void *g_rdx_help_win = NULL;
static void *g_rdx_help_headers[RDX_HELP_MAX_GROUPS];
static int g_rdx_help_group_topics[RDX_HELP_MAX_GROUPS];
static RdxHelpTopic g_rdx_help_topics[RDX_HELP_MAX_TOPICS];
static int g_rdx_help_ngroups = 0;
static int g_rdx_help_ntopics = 0;
static int g_rdx_help_suppress_notify = 0;

static void on_help_destroy(void *window, void *data) {
    (void)window;
    (void)data;
    g_rdx_help_win = NULL;
    if (!g_rdx_help_suppress_notify && g_rdx_app) {
        g_action_group_activate_action(g_rdx_app, "dialog-closed", NULL);
    }
    g_rdx_help_suppress_notify = 0;
}

static void on_help_search_changed(void *search, void *data) {
    (void)data;
    const char *qraw = gtk_editable_get_text(search);
    char q[128];
    rdx_lower_copy(qraw ? qraw : "", q, sizeof q);
    int group_visible[RDX_HELP_MAX_GROUPS];
    for (int g = 0; g < RDX_HELP_MAX_GROUPS; g++) group_visible[g] = 0;
    for (int i = 0; i < g_rdx_help_ntopics; i++) {
        RdxHelpTopic *t = &g_rdx_help_topics[i];
        int show = (q[0] == '\0' || strstr(t->hay, q) != NULL) ? 1 : 0;
        gtk_widget_set_visible(t->row, show);
        if (show && t->group >= 0 && t->group < RDX_HELP_MAX_GROUPS) {
            group_visible[t->group] = 1;
        }
    }
    for (int g = 0; g < g_rdx_help_ngroups; g++) {
        if (g_rdx_help_headers[g]) gtk_widget_set_visible(g_rdx_help_headers[g], group_visible[g]);
    }
}

static void rdx_help_present(void *win, const char *data) {
    char title[128] = "Radix Help";
    char placeholder[96] = "Search";

    g_rdx_help_ngroups = 0;
    g_rdx_help_ntopics = 0;

    void *hw = adw_window_new();
    g_object_ref_sink(hw);
    gtk_window_set_title(hw, title);
    gtk_window_set_default_size(hw, 700, 560);
    if (win) gtk_window_set_transient_for(hw, win);

    void *outer = gtk_box_new(1, 0);

    void *content = gtk_box_new(1, 8);
    gtk_widget_set_margin_top(content, 12);
    gtk_widget_set_margin_bottom(content, 12);
    gtk_widget_set_margin_start(content, 12);
    gtk_widget_set_margin_end(content, 12);

    void *search = gtk_search_entry_new();
    gtk_search_entry_set_placeholder_text(search, placeholder);
    gtk_box_append(content, search);

    void *list = gtk_list_box_new();
    gtk_widget_add_css_class(list, "boxed-list");
    gtk_list_box_set_selection_mode(list, 0);

    size_t total = strlen(data ? data : "");
    size_t start = 0u;
    int current_group = -1;
    while (start <= total) {
        size_t end = start;
        while (end < total && data[end] != '\n') end++;
        if (end > start) {
            const char *line = data + start;
            size_t len = end - start;
            if (data[start] == 'T' && data[start + 1] == '\t') {
                rdx_copy_field(line, len, 1, title, sizeof title);
                gtk_window_set_title(hw, title);
            } else if (data[start] == 'P' && data[start + 1] == '\t') {
                rdx_copy_field(line, len, 1, placeholder, sizeof placeholder);
                gtk_search_entry_set_placeholder_text(search, placeholder);
            } else if (data[start] == 'S' && data[start + 1] == '\t') {
                char name[160];
                rdx_copy_field(line, len, 1, name, sizeof name);
                void *hrow = gtk_list_box_row_new();
                gtk_list_box_row_set_selectable(hrow, 0);
                void *hlbl = gtk_label_new(name);
                gtk_label_set_xalign(hlbl, 0.0f);
                gtk_widget_add_css_class(hlbl, "heading");
                gtk_widget_add_css_class(hlbl, "dim-label");
                gtk_list_box_row_set_child(hrow, hlbl);
                gtk_list_box_append(list, hrow);
                current_group = g_rdx_help_ngroups;
                if (g_rdx_help_ngroups < RDX_HELP_MAX_GROUPS) {
                    g_rdx_help_headers[g_rdx_help_ngroups] = hrow;
                    g_rdx_help_group_topics[g_rdx_help_ngroups] = 0;
                    g_rdx_help_ngroups++;
                }
            } else if (data[start] == 'I' && data[start + 1] == '\t') {
                char name[160];
                rdx_copy_field(line, len, 1, name, sizeof name);
                void *trow = gtk_list_box_row_new();
                gtk_list_box_row_set_selectable(trow, 0);
                void *tlbl = gtk_label_new(name);
                gtk_label_set_xalign(tlbl, 0.0f);
                gtk_widget_set_margin_top(tlbl, 4);
                gtk_widget_set_margin_bottom(tlbl, 4);
                gtk_widget_set_margin_start(tlbl, 10);
                gtk_widget_set_margin_end(tlbl, 10);
                gtk_list_box_row_set_child(trow, tlbl);
                gtk_list_box_append(list, trow);
                if (g_rdx_help_ntopics < RDX_HELP_MAX_TOPICS) {
                    RdxHelpTopic *t = &g_rdx_help_topics[g_rdx_help_ntopics];
                    t->row = trow;
                    t->group = current_group;
                    rdx_lower_copy(name, t->hay, sizeof t->hay);
                    g_rdx_help_ntopics++;
                    if (current_group >= 0 && current_group < RDX_HELP_MAX_GROUPS) {
                        g_rdx_help_group_topics[current_group]++;
                    }
                }
            }
        }
        if (end >= total) break;
        start = end + 1u;
    }

    void *scroll = gtk_scrolled_window_new();
    gtk_scrolled_window_set_policy(scroll, 2, 1); // NEVER hscroll, automatic vscroll
    gtk_widget_set_vexpand(scroll, 1);
    gtk_scrolled_window_set_child(scroll, list);
    gtk_box_append(content, scroll);
    gtk_box_append(outer, content);

    adw_window_set_content(hw, outer);
    g_signal_connect_data(search, "search-changed",
                          (BloodGCallback)on_help_search_changed, NULL, NULL, 0);
    g_signal_connect_data(hw, "destroy", (BloodGCallback)on_help_destroy, NULL, NULL, 0);

    g_rdx_help_win = hw;
    gtk_window_present(hw);
    g_object_unref(hw);
}

// Present/close native dialog surfaces. kind: 0 none, 1 Formula, 2 Character
// Code, 3 About, 4 Shortcuts, 5 Preferences, 6 Rates, 7 Help window.
void blood_radix_sync_dialog(int32_t kind, const char *data) {
    if (!gtk_is_initialized()) return;
    rdx_install_css();
    if (kind == 5 && g_rdx_dialog_kind == 5 && g_rdx_dialog) {
        rdx_prefs_update(data);
        return;
    }
    if (kind == 1 && g_rdx_dialog_kind == 1 && g_rdx_dialog) {
        rdx_formula_update(data);
        return;
    }
    if (kind == 7 && g_rdx_help_win) {
        return;
    }
    if (kind == g_rdx_dialog_kind && kind != 7) return;
    if (g_rdx_dialog) {
        void *old = g_rdx_dialog;
        int32_t old_kind = g_rdx_dialog_kind;
        g_rdx_dialog = NULL;
        g_rdx_dialog_kind = 0;
        if (old_kind == 5) rdx_prefs_cleanup();
        adw_dialog_close(old);
    }
    if (g_rdx_help_win && kind != 7) {
        void *h = g_rdx_help_win;
        g_rdx_help_win = NULL;
        g_rdx_help_suppress_notify = 1;
        gtk_window_close(h);
    }
    if (kind == 0) return;
    if (kind != 1 && kind != 2 && kind != 3 && kind != 4 && kind != 5
        && kind != 6 && kind != 7) return;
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
    if (kind == 1) {
        rdx_formula_present(win, data ? data : "");
        return;
    }
    if (kind == 2) {
        rdx_charcode_present(win, data ? data : "");
        return;
    }
    if (kind == 5) {
        rdx_prefs_build_and_present(win, data ? data : "");
        return;
    }
    if (kind == 6) {
        rdx_rates_dialog_present(win, data ? data : "");
        return;
    }
    if (kind == 7) {
        rdx_help_present(win, data ? data : "");
        return;
    }
    if (kind == 3) {
        void *dlg = adw_about_dialog_new();
        g_object_ref_sink(dlg);
        adw_about_dialog_set_application_name(dlg, "Radix");
        adw_about_dialog_set_application_icon(dlg, "io.github.hakergeniusz.Radix");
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
// buttons. Data is supplied by Blood (catalog banks, user functions/variables,
// localized labels); row activation inserts into the entry at the caret and
// variable deletion routes back through hidden app actions.
// ---------------------------------------------------------------------------
extern void *gtk_popover_new(void);
extern void *gtk_popover_menu_new_from_model(void *model);
extern void gtk_popover_set_offset(void *popover, int x_offset, int y_offset);
extern void gtk_widget_set_parent(void *widget, void *parent);
extern void gtk_widget_unparent(void *widget);
extern void gtk_popover_popup(void *popover);
extern void gtk_popover_popdown(void *popover);
extern void gtk_popover_set_child(void *popover, void *child);
extern void *gtk_box_new(int orientation, int spacing);
extern void gtk_box_append(void *box, void *child);
extern void *gtk_label_new(const char *text);
extern void gtk_label_set_text(void *label, const char *text);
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
extern void *gtk_search_entry_new(void);
extern void gtk_search_entry_set_placeholder_text(void *entry, const char *text);
extern const char *gtk_editable_get_text(void *editable);
extern void gtk_editable_set_text(void *editable, const char *text);
extern void *gtk_image_new_from_icon_name(const char *icon_name);
extern void *g_object_set_data_full(void *object, const char *key, void *data, void (*destroy)(void *));
extern void *g_object_get_data(void *object, const char *key);
extern char *g_strdup(const char *str);
extern void g_free(void *mem);
extern void gtk_widget_set_sensitive(void *widget, int sensitive);
extern void gtk_widget_set_valign(void *widget, int align);
extern void gtk_widget_set_halign(void *widget, int align);
extern void gtk_widget_set_vexpand(void *widget, int expand);
extern int gtk_widget_get_visible(void *widget);
extern int gtk_list_box_row_get_index(void *row);
extern void *g_object_set_data(void *object, const char *key, void *data);

typedef struct {
    char cat[64];
    char search[96];
    char label[192];
    char token[96];
    char kind; // 'F' builtin function, 'U' user function, 'V' constant
} RdxPickItem;

typedef struct {
    char name[64];
    int32_t defined;
} RdxPickCat;

typedef struct {
    void *app;
    void *list;
    void *search;
    void *popover;
    void *entry_name;
    void *entry_assign;
    void *arg_label;
    void *user_list;
    void *user_box;
    int32_t n;
    RdxPickItem items[256];
    RdxPickCat cats[32];
    int32_t ncat;
    int32_t in_results;
    int32_t is_fx;
    int32_t arg_count;
    char placeholder[96];
    char no_funcs[128];
    char args_tip[128];
    char insert_tip[128];
    char constants_hdr[96];
    char delete_tip[96];
    char assign_ph[128];
    char underscore_lbl[256];
    char rand_lbl[48];
    int32_t nuser;
    char user_names[64][64];
    char user_labels[64][192];
    char raw_data[32768];
} RdxPicker;

typedef struct {
    RdxPicker *p;
    int32_t kind; // 0 category, 1 back, 2 item, 3 underscore, 4 rand, 5 header, 6 disabled
    int32_t idx;
    int32_t cat;
} RdxRowInfo;

static void on_rdx_user_delete(void *button, void *data);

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

static void rdx_copy_field(const char *line, size_t len, int want, char *out, size_t cap) {
    if (cap == 0u) return;
    out[0] = '\0';
    size_t pos = 0u;
    int idx = 0;
    while (pos <= len) {
        size_t start = pos;
        while (pos < len && line[pos] != '\t') pos++;
        if (idx == want) {
            size_t n = pos - start;
            if (n + 1u > cap) n = cap - 1u;
            memcpy(out, line + start, n);
            out[n] = '\0';
            return;
        }
        idx++;
        if (pos >= len) break;
        pos++;
    }
}

static int rdx_to_int_field(const char *line, size_t len, int want) {
    char tmp[32];
    rdx_copy_field(line, len, want, tmp, sizeof tmp);
    int v = 0;
    for (const char *p = tmp; *p >= '0' && *p <= '9'; p++) v = v * 10 + (*p - '0');
    return v;
}

static void rdx_insert_into_entry(const char *text) {
    if (!text || !*text) return;
    if (!gtk_is_initialized()) return;
    void *main_btn = NULL;
    void *mode_btn = NULL;
    void *root = rdx_find_root(&main_btn, &mode_btn);
    if (!root) return;
    void *entry = rdx_find_class(root, "entry-text");
    if (!entry) return;
    int pos = gtk_editable_get_position(entry);
    int sel_s = 0;
    int sel_e = 0;
    if (gtk_editable_get_selection_bounds(entry, &sel_s, &sel_e) && sel_s != sel_e) {
        gtk_editable_delete_text(entry, sel_s, sel_e);
        pos = sel_s;
    }
    const char *cur = gtk_editable_get_text(entry);
    int chars = 0;
    if (cur) {
        for (const char *p = cur; *p; p++) {
            if (((unsigned char)*p & 0xC0u) != 0x80u) chars++;
        }
    }
    if (pos < 0) pos = 0;
    if (pos > chars) pos = chars;
    gtk_widget_grab_focus(entry);
    gtk_editable_select_region(entry, pos, pos);
    gtk_editable_insert_text(entry, text, -1, &pos);
    gtk_editable_select_region(entry, pos, pos);
    rdx_refocus_entry_later();
}

static void rdx_pick_finish_insert(RdxPicker *p, const char *text) {
    if (p && p->popover) gtk_popover_popdown(p->popover);
    rdx_insert_into_entry(text);
}


static void rdx_pick_add_row(RdxPicker *p, int32_t kind, int32_t idx, int32_t cat,
                             const char *label, gboolean chevron, gboolean back, gboolean interactive) {
    void *row = gtk_list_box_row_new();
    void *box = gtk_box_new(0, 8);
    gtk_widget_set_margin_start(box, back ? 10 : 14);
    gtk_widget_set_margin_end(box, 14);
    gtk_widget_set_margin_top(box, kind == 5 ? 14 : 12);
    gtk_widget_set_margin_bottom(box, kind == 5 ? 6 : 12);
    if (back) {
        void *img = gtk_image_new_from_icon_name("pan-start-symbolic");
        gtk_box_append(box, img);
    }
    void *lbl = gtk_label_new(label ? label : "");
    gtk_label_set_xalign(lbl, 0.0f);
    gtk_widget_set_hexpand(lbl, 1);
    gtk_box_append(box, lbl);
    if (chevron) {
        void *img = gtk_image_new_from_icon_name("pan-end-symbolic");
        gtk_box_append(box, img);
    }
    gtk_list_box_row_set_child(row, box);
    gtk_list_box_row_set_activatable(row, interactive ? 1 : 0);
    gtk_widget_set_visible(box, 1);
    gtk_widget_set_visible(lbl, 1);
    gtk_widget_set_visible(row, 1);
    if (kind == 5) {
        gtk_widget_add_css_class(lbl, "heading");
    }
    if (!interactive && kind == 6) {
        gtk_widget_set_sensitive(row, 0);
    }
    RdxRowInfo *ri = (RdxRowInfo *)malloc(sizeof(RdxRowInfo));
    if (ri) {
        ri->p = p;
        ri->kind = kind;
        ri->idx = idx;
        ri->cat = cat;
        g_object_set_data_full(row, "rdx-ri", ri, free);
    }
    gtk_list_box_append(p->list, row);
}

static void rdx_pick_show_categories(RdxPicker *p) {
    if (!p || !p->list) return;
    rdx_pick_clear_list(p->list);
    p->in_results = 0;
    for (int32_t c = 0; c < p->ncat; c++) {
        rdx_pick_add_row(p, 0, 0, c, p->cats[c].name, 1, 0, 1);
    }
}

static void rdx_pick_show_main(RdxPicker *p) {
    if (!p || !p->list) return;
    rdx_pick_clear_list(p->list);
    p->in_results = 0;
    if (p->underscore_lbl[0]) rdx_pick_add_row(p, 3, 0, 0, p->underscore_lbl, 0, 0, 1);
    if (p->rand_lbl[0]) rdx_pick_add_row(p, 4, 0, 0, p->rand_lbl, 0, 0, 1);
    if (p->constants_hdr[0]) rdx_pick_add_row(p, 5, 0, 0, p->constants_hdr, 0, 0, 0);
    for (int32_t c = 0; c < p->ncat; c++) {
        rdx_pick_add_row(p, 0, 0, c, p->cats[c].name, 1, 0, 1);
    }
}

static void rdx_pick_show_category(RdxPicker *p, int32_t cat) {
    if (!p || !p->list) return;
    rdx_pick_clear_list(p->list);
    p->in_results = 0;
    const char *cat_name = (cat >= 0 && cat < p->ncat) ? p->cats[cat].name : "";
    rdx_pick_add_row(p, 1, 0, cat, cat_name, 0, 1, 1);
    char want_kind = p->is_fx ? 'F' : 'V';
    int32_t count = 0;
    for (int32_t i = 0; i < p->n; i++) {
        if (p->items[i].kind != want_kind) continue;
        if (strcmp(p->items[i].cat, cat_name) == 0) {
            rdx_pick_add_row(p, 2, i, cat, p->items[i].label, 0, 0, 1);
            count++;
        }
    }
    if (p->is_fx) {
        for (int32_t i = 0; i < p->n; i++) {
            if (p->items[i].kind != 'U') continue;
            if (strcmp(p->items[i].cat, cat_name) == 0) {
                rdx_pick_add_row(p, 2, i, cat, p->items[i].label, 0, 0, 1);
                count++;
            }
        }
    }
    if (count == 0 && cat >= 0 && cat < p->ncat && p->cats[cat].defined) {
        rdx_pick_add_row(p, 6, 0, cat, p->no_funcs[0] ? p->no_funcs : "No functions defined", 0, 0, 0);
    }
}

static void rdx_pick_apply_search(RdxPicker *p) {
    if (!p || !p->list || !p->search) return;
    const char *q = gtk_editable_get_text(p->search);
    if (!q || !*q) {
        rdx_pick_show_categories(p);
        return;
    }
    rdx_pick_clear_list(p->list);
    p->in_results = 1;
    for (int32_t i = 0; i < p->n; i++) {
        if (p->items[i].kind != 'F') continue;
        if (rdx_contains_ci(p->items[i].search, q)) {
            rdx_pick_add_row(p, 2, i, 0, p->items[i].search, 0, 0, 1);
        }
    }
}

static void rdx_pick_rebuild_user_rows(RdxPicker *p) {
    if (!p || !p->user_list) return;
    rdx_pick_clear_list(p->user_list);
    for (int32_t i = 0; i < p->nuser; i++) {
        void *row = gtk_list_box_row_new();
        void *box = gtk_box_new(0, 8);
        gtk_widget_set_margin_start(box, 14);
        gtk_widget_set_margin_end(box, 14);
        gtk_widget_set_margin_top(box, 10);
        gtk_widget_set_margin_bottom(box, 10);
        void *lbl = gtk_label_new(p->user_labels[i]);
        gtk_label_set_xalign(lbl, 0.0f);
        gtk_widget_set_hexpand(lbl, 1);
        gtk_box_append(box, lbl);
        void *del = gtk_button_new_from_icon_name("user-trash-symbolic");
        gtk_widget_add_css_class(del, "flat");
        gtk_widget_set_tooltip_text(del, p->delete_tip[0] ? p->delete_tip : "Delete");
        gtk_widget_set_visible(del, 1);
        g_object_set_data(del, "rdx-user-idx", (void *)(uintptr_t)(i + 1));
        g_signal_connect_data(del, "clicked", (BloodGCallback)on_rdx_user_delete, p, NULL, 0);
        gtk_box_append(box, del);
        gtk_list_box_row_set_child(row, box);
        gtk_list_box_row_set_activatable(row, 1);
        gtk_widget_set_visible(row, 1);
        gtk_list_box_append(p->user_list, row);
    }
    if (p->user_box) gtk_widget_set_visible(p->user_box, p->nuser > 0 ? 1 : 0);
}

static void rdx_pick_parse(RdxPicker *p, const char *data, int is_fx) {
    if (!p) return;
    p->is_fx = is_fx;
    p->n = 0;
    p->ncat = 0;
    p->nuser = 0;
    p->placeholder[0] = '\0';
    p->no_funcs[0] = '\0';
    p->args_tip[0] = '\0';
    p->insert_tip[0] = '\0';
    p->constants_hdr[0] = '\0';
    p->delete_tip[0] = '\0';
    p->assign_ph[0] = '\0';
    p->underscore_lbl[0] = '\0';
    p->rand_lbl[0] = '\0';
    if (!data) return;
    size_t total = strlen(data);
    size_t start = 0u;
    while (start <= total) {
        size_t end = start;
        while (end < total && data[end] != '\n') end++;
        if (end > start) {
            const char *line = data + start;
            size_t len = end - start;
            char tag[4];
            rdx_copy_field(line, len, 0, tag, sizeof tag);
            if (strcmp(tag, "P") == 0) rdx_copy_field(line, len, 1, p->placeholder, sizeof p->placeholder);
            else if (strcmp(tag, "E") == 0) rdx_copy_field(line, len, 1, p->no_funcs, sizeof p->no_funcs);
            else if (strcmp(tag, "T") == 0) rdx_copy_field(line, len, 1, p->args_tip, sizeof p->args_tip);
            else if (strcmp(tag, "I") == 0) rdx_copy_field(line, len, 1, p->insert_tip, sizeof p->insert_tip);
            else if (strcmp(tag, "H") == 0) rdx_copy_field(line, len, 1, p->constants_hdr, sizeof p->constants_hdr);
            else if (strcmp(tag, "D") == 0) rdx_copy_field(line, len, 1, p->delete_tip, sizeof p->delete_tip);
            else if (strcmp(tag, "N") == 0) rdx_copy_field(line, len, 1, p->assign_ph, sizeof p->assign_ph);
            else if (strcmp(tag, "A") == 0) rdx_copy_field(line, len, 1, p->underscore_lbl, sizeof p->underscore_lbl);
            else if (strcmp(tag, "R") == 0) rdx_copy_field(line, len, 1, p->rand_lbl, sizeof p->rand_lbl);
            else if (strcmp(tag, "FC") == 0 || strcmp(tag, "VC") == 0) {
                if (p->ncat < 32) {
                    RdxPickCat *c = &p->cats[p->ncat++];
                    rdx_copy_field(line, len, 1, c->name, sizeof c->name);
                    c->defined = strcmp(tag, "FC") == 0 ? rdx_to_int_field(line, len, 2) : 0;
                }
            } else if (strcmp(tag, "F") == 0) {
                if (p->n < 256) {
                    RdxPickItem *it = &p->items[p->n++];
                    it->kind = 'F';
                    rdx_copy_field(line, len, 1, it->cat, sizeof it->cat);
                    rdx_copy_field(line, len, 2, it->search, sizeof it->search);
                    rdx_copy_field(line, len, 3, it->label, sizeof it->label);
                    rdx_copy_field(line, len, 4, it->token, sizeof it->token);
                }
            } else if (strcmp(tag, "U") == 0) {
                if (p->n < 256) {
                    RdxPickItem *it = &p->items[p->n++];
                    it->kind = 'U';
                    rdx_copy_field(line, len, 1, it->cat, sizeof it->cat);
                    it->search[0] = '\0';
                    rdx_copy_field(line, len, 2, it->label, sizeof it->label);
                    rdx_copy_field(line, len, 3, it->token, sizeof it->token);
                }
            } else if (strcmp(tag, "V") == 0) {
                if (p->n < 256) {
                    RdxPickItem *it = &p->items[p->n++];
                    it->kind = 'V';
                    rdx_copy_field(line, len, 1, it->cat, sizeof it->cat);
                    it->search[0] = '\0';
                    rdx_copy_field(line, len, 2, it->label, sizeof it->label);
                    rdx_copy_field(line, len, 3, it->token, sizeof it->token);
                }
            } else if (strcmp(tag, "UV") == 0) {
                if (p->nuser < 64) {
                    rdx_copy_field(line, len, 1, p->user_names[p->nuser], sizeof p->user_names[0]);
                    rdx_copy_field(line, len, 2, p->user_labels[p->nuser], sizeof p->user_labels[0]);
                    p->nuser++;
                }
            }
        }
        if (end >= total) break;
        start = end + 1u;
    }
}

static void rdx_pick_refresh_view(RdxPicker *p) {
    if (!p) return;
    if (p->is_fx) {
        if (p->search && gtk_editable_get_text(p->search) && *gtk_editable_get_text(p->search)) {
            rdx_pick_apply_search(p);
        } else {
            rdx_pick_show_categories(p);
        }
    } else {
        rdx_pick_show_main(p);
        rdx_pick_rebuild_user_rows(p);
    }
}

static void on_rdx_pick_search(void *search, void *data) {
    (void)search;
    RdxPicker *p = (RdxPicker *)data;
    if (!p) return;
    rdx_pick_apply_search(p);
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
        if (p->is_fx) rdx_pick_show_categories(p);
        else rdx_pick_show_main(p);
    } else if (ri->kind == 2) {
        if (ri->idx >= 0 && ri->idx < p->n) {
            char tmp[96];
            strncpy(tmp, p->items[ri->idx].token, sizeof tmp - 1u);
            tmp[sizeof tmp - 1u] = '\0';
            rdx_pick_finish_insert(p, tmp);
        } else if (p->popover) {
            gtk_popover_popdown(p->popover);
        }
    } else if (ri->kind == 3) {
        rdx_pick_finish_insert(p, "_");
    } else if (ri->kind == 4) {
        rdx_pick_finish_insert(p, "rand");
    }
}

static void on_rdx_user_row(void *box, void *row, void *data) {
    (void)box;
    RdxPicker *p = (RdxPicker *)data;
    if (!p) return;
    int idx = gtk_list_box_row_get_index(row);
    if (idx >= 0 && idx < p->nuser) {
        char tmp[64];
        strncpy(tmp, p->user_names[idx], sizeof tmp - 1u);
        tmp[sizeof tmp - 1u] = '\0';
        rdx_pick_finish_insert(p, tmp);
    }
}

static void on_rdx_user_delete(void *button, void *data) {
    RdxPicker *p = (RdxPicker *)data;
    if (!p) return;
    int idx = (int)(uintptr_t)g_object_get_data(button, "rdx-user-idx");
    if (idx < 1 || idx > p->nuser) return;
    const char *name = p->user_names[idx - 1];
    size_t n = strlen(name);
    if (n >= sizeof g_rdx_pick_pending) n = sizeof g_rdx_pick_pending - 1u;
    memcpy(g_rdx_pick_pending, name, n);
    g_rdx_pick_pending[n] = '\0';
    g_rdx_pick_pending_set = 1;
    if (p->app) g_action_group_activate_action(p->app, "picker-delete-var", NULL);
}

static void on_rdx_arg_minus(void *btn, void *data) {
    (void)btn;
    RdxPicker *p = (RdxPicker *)data;
    if (!p) return;
    if (p->arg_count > 1) p->arg_count--;
    if (p->arg_label) {
        char buf[16];
        snprintf(buf, sizeof buf, "%d", p->arg_count);
        gtk_label_set_text(p->arg_label, buf);
    }
}

static void on_rdx_arg_plus(void *btn, void *data) {
    (void)btn;
    RdxPicker *p = (RdxPicker *)data;
    if (!p) return;
    if (p->arg_count < 12) p->arg_count++;
    if (p->arg_label) {
        char buf[16];
        snprintf(buf, sizeof buf, "%d", p->arg_count);
        gtk_label_set_text(p->arg_label, buf);
    }
}

static void rdx_param_name(int i, char *out, size_t cap) {
    static const char *names[12] = {
        "x", "y", "z", "a", "b", "d", "u", "v", "w", "s", "t", "n"
    };
    if (i >= 0 && i < 12) {
        snprintf(out, cap, "%s", names[i]);
    } else {
        snprintf(out, cap, "p%d", i + 1);
    }
}

static void on_rdx_builder_add(void *btn, void *data) {
    (void)btn;
    RdxPicker *p = (RdxPicker *)data;
    if (!p || !p->entry_name) return;
    const char *raw = gtk_editable_get_text(p->entry_name);
    if (!raw) return;
    char name[48];
    size_t n = 0u;
    for (const char *s = raw; *s && n + 1u < sizeof name; s++) {
        char c = *s;
        if (c == ' ' || c == '\t') continue;
        if (c >= 'A' && c <= 'Z') c = (char)(c + 32);
        name[n++] = c;
    }
    name[n] = '\0';
    if (n == 0u) return;
    for (size_t i = 0; i < n; i++) {
        if (!((name[i] >= 'a' && name[i] <= 'z') || name[i] == '_')) return;
    }
    int count = p->arg_count < 1 ? 1 : p->arg_count;
    if (count > 12) count = 12;
    char tpl[512];
    size_t used = 0u;
    used += (size_t)snprintf(tpl + used, sizeof tpl - used, "%s(", name);
    for (int i = 0; i < count && used + 32u < sizeof tpl; i++) {
        char pn[16];
        rdx_param_name(i, pn, sizeof pn);
        used += (size_t)snprintf(tpl + used, sizeof tpl - used, "%s%s", i > 0 ? "; " : "", pn);
    }
    if (used + 8u < sizeof tpl) snprintf(tpl + used, sizeof tpl - used, ") = ");
    rdx_pick_finish_insert(p, tpl);
}

static void on_rdx_assign_clicked(void *btn, void *data) {
    (void)btn;
    RdxPicker *p = (RdxPicker *)data;
    if (!p || !p->entry_assign) return;
    const char *raw = gtk_editable_get_text(p->entry_assign);
    if (!raw) return;
    char name[64];
    size_t n = 0u;
    while (*raw == ' ' || *raw == '\t') raw++;
    while (*raw && *raw != ' ' && *raw != '\t' && *raw != '\n' && n + 2u < sizeof name) {
        name[n++] = *raw++;
    }
    name[n] = '\0';
    if (n == 0u) return;
    char tpl[96];
    snprintf(tpl, sizeof tpl, "%s=", name);
    rdx_pick_finish_insert(p, tpl);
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
    rdx_pick_refresh_view(p);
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
    p->arg_count = 1;
    p->app = g_rdx_app;
    strncpy(p->raw_data, data, sizeof(p->raw_data) - 1u);
    p->raw_data[sizeof(p->raw_data) - 1u] = '\0';
    rdx_pick_parse(p, p->raw_data, is_fx);
    void *popover = gtk_popover_new();
    gtk_widget_set_parent(popover, button);
    void *box = gtk_box_new(1, 6);
    gtk_widget_set_size_request(box, is_fx ? 260 : 240, 360);
    gtk_widget_set_margin_start(box, 8);
    gtk_widget_set_margin_end(box, 8);
    gtk_widget_set_margin_top(box, 8);
    gtk_widget_set_margin_bottom(box, 8);
    void *list = gtk_list_box_new();
    gtk_widget_add_css_class(list, "fx-menu");
    gtk_list_box_set_activate_on_single_click(list, 1);
    void *sw = gtk_scrolled_window_new();
    gtk_widget_set_hexpand(sw, 1);
    gtk_widget_set_vexpand(sw, 1);
    gtk_widget_set_size_request(sw, -1, 280);
    gtk_scrolled_window_set_policy(sw, 2, 1);
    gtk_scrolled_window_set_child(sw, list);
    gtk_box_append(box, sw);
    p->list = list;
    p->popover = popover;
    if (is_fx) {
        void *search = gtk_search_entry_new();
        gtk_search_entry_set_placeholder_text(search, p->placeholder[0] ? p->placeholder : "Function name");
        gtk_box_append(box, search);
        p->search = search;
        void *builder = gtk_box_new(0, 6);
        gtk_widget_set_halign(builder, 2);
        void *name_entry = gtk_entry_new();
        gtk_entry_set_placeholder_text(name_entry, "name");
        gtk_editable_set_text(name_entry, "f");
        gtk_widget_set_size_request(name_entry, 72, -1);
        gtk_widget_set_tooltip_text(name_entry, p->placeholder[0] ? p->placeholder : "Function name");
        gtk_widget_set_visible(name_entry, 1);
        gtk_box_append(builder, name_entry);
        p->entry_name = name_entry;
        void *arg_label = gtk_label_new("1");
        gtk_widget_set_margin_start(arg_label, 8);
        gtk_widget_set_margin_end(arg_label, 8);
        gtk_box_append(builder, arg_label);
        p->arg_label = arg_label;
        void *pager = gtk_box_new(0, 0);
        gtk_widget_add_css_class(pager, "linked");
        void *minus = gtk_button_new_with_label("−");
        gtk_widget_add_css_class(minus, "flat");
        gtk_widget_set_tooltip_text(minus, p->args_tip[0] ? p->args_tip : "Number of arguments");
        g_signal_connect_data(minus, "clicked", (BloodGCallback)on_rdx_arg_minus, p, NULL, 0);
        gtk_widget_set_visible(minus, 1);
        gtk_box_append(pager, minus);
        void *plus = gtk_button_new_with_label("+");
        gtk_widget_add_css_class(plus, "flat");
        gtk_widget_set_tooltip_text(plus, p->args_tip[0] ? p->args_tip : "Number of arguments");
        g_signal_connect_data(plus, "clicked", (BloodGCallback)on_rdx_arg_plus, p, NULL, 0);
        gtk_widget_set_visible(plus, 1);
        gtk_box_append(pager, plus);
        gtk_box_append(builder, pager);
        void *add = gtk_button_new_from_icon_name("list-add-symbolic");
        gtk_widget_add_css_class(add, "flat");
        gtk_widget_set_tooltip_text(add, p->insert_tip[0] ? p->insert_tip : "Insert function definition template");
        g_signal_connect_data(add, "clicked", (BloodGCallback)on_rdx_builder_add, p, NULL, 0);
        gtk_widget_set_visible(add, 1);
        gtk_box_append(builder, add);
        gtk_box_append(box, builder);
    } else {
        void *user_box = gtk_box_new(1, 0);
        void *user_list = gtk_list_box_new();
        gtk_widget_add_css_class(user_list, "fx-menu");
        gtk_list_box_set_activate_on_single_click(user_list, 1);
        gtk_box_append(user_box, user_list);
        gtk_box_append(box, user_box);
        p->user_box = user_box;
        p->user_list = user_list;
        void *assign_row = gtk_box_new(0, 6);
        void *assign_entry = gtk_entry_new();
        gtk_entry_set_placeholder_text(assign_entry, p->assign_ph[0] ? p->assign_ph : "Variable name");
        gtk_widget_set_visible(assign_entry, 1);
        gtk_box_append(assign_row, assign_entry);
        p->entry_assign = assign_entry;
        void *assign_btn = gtk_button_new_from_icon_name("go-down-symbolic");
        gtk_widget_add_css_class(assign_btn, "flat");
        gtk_widget_set_tooltip_text(assign_btn, p->assign_ph[0] ? p->assign_ph : "Variable name");
        g_signal_connect_data(assign_btn, "clicked", (BloodGCallback)on_rdx_assign_clicked, p, NULL, 0);
        gtk_widget_set_visible(assign_btn, 1);
        gtk_box_append(assign_row, assign_btn);
        gtk_box_append(box, assign_row);
    }
    gtk_popover_set_child(popover, box);
    g_signal_connect_data(button, "clicked", (BloodGCallback)on_rdx_pick_clicked, p, NULL, 0);
    g_signal_connect_data(button, "destroy", (BloodGCallback)on_rdx_pick_destroy, p, NULL, 0);
    g_signal_connect_data(list, "row-activated", (BloodGCallback)on_rdx_pick_row, NULL, NULL, 0);
    if (is_fx) {
        g_signal_connect_data(p->search, "search-changed", (BloodGCallback)on_rdx_pick_search, p, NULL, 0);
    } else {
        g_signal_connect_data(p->user_list, "row-activated", (BloodGCallback)on_rdx_user_row, p, NULL, 0);
    }
    rdx_pick_refresh_view(p);
    g_object_set_data_full(button, "rdx-picker", p, rdx_free_picker);
}

static void rdx_apply_pickers(void *root, const char *fx_data, const char *vars_data) {
    if (!root) return;
    void *fx_btn = rdx_find_class(root, "radix-fx-btn");
    if (fx_btn && fx_data && fx_data[0]) {
        RdxPicker *p = (RdxPicker *)g_object_get_data(fx_btn, "rdx-picker");
        if (!p) {
            rdx_attach_picker(fx_btn, fx_data, 1);
        } else if (strcmp(p->raw_data, fx_data) != 0) {
            strncpy(p->raw_data, fx_data, sizeof(p->raw_data) - 1u);
            p->raw_data[sizeof(p->raw_data) - 1u] = '\0';
            rdx_pick_parse(p, p->raw_data, 1);
            if (p->popover && gtk_widget_get_visible(p->popover)) rdx_pick_refresh_view(p);
        }
    }
    void *vars_btn = rdx_find_class(root, "radix-vars-btn");
    if (vars_btn && vars_data && vars_data[0]) {
        RdxPicker *p = (RdxPicker *)g_object_get_data(vars_btn, "rdx-picker");
        if (!p) {
            rdx_attach_picker(vars_btn, vars_data, 0);
        } else if (strcmp(p->raw_data, vars_data) != 0) {
            strncpy(p->raw_data, vars_data, sizeof(p->raw_data) - 1u);
            p->raw_data[sizeof(p->raw_data) - 1u] = '\0';
            rdx_pick_parse(p, p->raw_data, 0);
            if (p->popover && gtk_widget_get_visible(p->popover)) rdx_pick_refresh_view(p);
        }
    }
}

// Error token highlight: mirrors the reference GtkTextTag range by selecting
// the offending character span in the entry (CSS recolors selection pink/red),
// while keeping the caret at the end so typing appends like the reference.
static int64_t g_rdx_err_sel_start = -1;
static int64_t g_rdx_err_sel_end = -1;
static int32_t g_rdx_err_sel_active = 0;
static int rdx_apply_err_sel_cb(void *data) {
    (void)data;
    if (g_rdx_err_sel_start < 0) return 0;
    void *main_btn = NULL;
    void *mode_btn = NULL;
    void *root = rdx_find_root(&main_btn, &mode_btn);
    void *entry = root ? rdx_find_class(root, "entry-text") : NULL;
    if (entry) {
        int a = (int)g_rdx_err_sel_start;
        int b = (int)g_rdx_err_sel_end;
        if (b > a) {
            gtk_editable_select_region(entry, a, b);
            g_rdx_err_sel_active = 1;
        } else {
            gtk_editable_set_position(entry, a);
            g_rdx_err_sel_active = 0;
        }
    }
    g_rdx_err_sel_start = -1;
    return 0;
}
void blood_radix_select_error_range(int64_t start, int64_t end) {
    if (!gtk_is_initialized()) return;
    g_rdx_err_sel_start = start;
    g_rdx_err_sel_end = end;
    g_timeout_add(60u, rdx_apply_err_sel_cb, NULL);
}

// ---------------------------------------------------------------------------
// Currency-code entry auto-completion (popover above entry, Tab accepts the
// first match, Escape dismisses) and keyboard-entry remaps (×/÷, Ctrl+R/I/P/T,
// subscript/superscript digits, floor/ceiling pairs, '=' evaluate).
// ---------------------------------------------------------------------------
typedef struct {
    int x;
    int y;
    int width;
    int height;
} GdkRectR;

extern void gtk_popover_set_autohide(void *popover, int autohide);
extern void gtk_popover_set_pointing_to(void *popover, const GdkRectR *rect);
extern void gtk_popover_set_position(void *popover, int position);
extern void gtk_scrolled_window_set_max_content_height(void *sw, int height);
extern void gtk_scrolled_window_set_propagate_natural_height(void *sw, int propagate);

typedef struct {
    char code[8];
    char name[96];
    char symbol[24];
    int32_t fav;
} RdxCurrEntry;

static RdxCurrEntry g_rdx_comp_currs[256];
static int32_t g_rdx_comp_ncurrs = 0;
static int32_t g_rdx_comp_show = 0;
static int32_t g_rdx_comp_display = 0;
static char g_rdx_comp_raw[32768] = "";
static void *g_rdx_comp_popover = NULL;
static void *g_rdx_comp_list = NULL;
static void *g_rdx_comp_entry = NULL;
static int32_t g_rdx_comp_visible = 0;
static int32_t g_rdx_comp_syncing = 0;
static char g_rdx_comp_first[8] = "";
static int32_t g_rdx_last_star = 0;

// Pending caret restores (calc entry + both conversion value entries) and
// last-focused conversion-entry snapshot. UTF-8 aware char-offset helpers
// keep GtkEditable positions (char offsets) and Blood's EditOp offsets aligned.
static int64_t g_caret_pos = -1;
static int32_t g_conv_caret_row = -1;
static int32_t g_conv_caret_pos = -1;
static int32_t g_conv_caret_scheduled = 0;
static int32_t g_conv_last_row = -1;
static int32_t g_conv_last_caret = 0;
static int32_t g_conv_last_sel_s = 0;
static int32_t g_conv_last_sel_e = 0;

static int rdx_trace_enabled(void) {
    const char *v = getenv("RADIX_TRACE");
    return v != NULL && *v != '\0';
}

static int rdx_char_count(const char *text) {
    int n = 0;
    if (!text) return 0;
    for (const unsigned char *p = (const unsigned char *)text; *p; p++) {
        if ((*p & 0xC0u) != 0x80u) n++;
    }
    return n;
}

static int rdx_clamp_pos(const char *text, int pos) {
    int n = rdx_char_count(text);
    if (pos < 0) return 0;
    if (pos > n) return n;
    return pos;
}

static size_t rdx_char_to_byte(const char *text, int pos) {
    if (!text) return 0u;
    size_t off = 0u;
    int chars = 0;
    size_t len = strlen(text);
    while (off < len && chars < pos) {
        off++;
        while (off < len && (((unsigned char)text[off] & 0xC0u) == 0x80u)) off++;
        chars++;
    }
    return off;
}

static void rdx_lower_copy(const char *src, char *dst, size_t cap) {
    if (cap == 0u) return;
    size_t n = 0u;
    if (src) {
        while (src[n] && n + 1u < cap) {
            char c = src[n];
            if (c >= 'A' && c <= 'Z') c = (char)(c + 32);
            dst[n] = c;
            n++;
        }
    }
    dst[n] = '\0';
}

static int rdx_prefix_ci(const char *s, const char *tok_l) {
    if (!s || !tok_l) return 0;
    while (*tok_l) {
        char a = *s;
        if (a >= 'A' && a <= 'Z') a = (char)(a + 32);
        char b = *tok_l;
        if (b >= 'A' && b <= 'Z') b = (char)(b + 32);
        if (!a || a != b) return 0;
        s++;
        tok_l++;
    }
    return 1;
}

static int rdx_comp_cmp(const void *pa, const void *pb) {
    const RdxCurrEntry *a = (const RdxCurrEntry *)pa;
    const RdxCurrEntry *b = (const RdxCurrEntry *)pb;
    char al[128], bl[128];
    rdx_lower_copy(a->name, al, sizeof al);
    rdx_lower_copy(b->name, bl, sizeof bl);
    int c = strcmp(al, bl);
    if (c != 0) return c;
    return strcmp(a->code, b->code);
}

static void rdx_comp_popdown(void) {
    if (g_rdx_comp_popover) {
        gtk_popover_popdown(g_rdx_comp_popover);
    }
    g_rdx_comp_visible = 0;
}

static void rdx_comp_replace(const char *code) {
    if (!g_rdx_comp_entry || !code || !*code) return;
    const char *text = gtk_editable_get_text(g_rdx_comp_entry);
    if (!text) text = "";
    size_t len = strlen(text);
    size_t n = 0u;
    while (n < len) {
        char c = text[len - 1u - n];
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) n++;
        else break;
    }
    if (n == 0u) {
        int pos = gtk_editable_get_position(g_rdx_comp_entry);
        gtk_editable_insert_text(g_rdx_comp_entry, code, -1, &pos);
    } else {
        size_t start_byte = len - n;
        int start_chars = 0;
        for (size_t i = 0; i < start_byte; i++) {
            if (((unsigned char)text[i] & 0xC0u) != 0x80u) start_chars++;
        }
        g_rdx_comp_syncing = 1;
        gtk_editable_delete_text(g_rdx_comp_entry, start_chars, start_chars + (int)n);
        int pos = start_chars;
        gtk_editable_insert_text(g_rdx_comp_entry, code, -1, &pos);
        gtk_editable_select_region(g_rdx_comp_entry, pos, pos);
        g_rdx_comp_syncing = 0;
    }
    rdx_comp_popdown();
    gtk_widget_grab_focus(g_rdx_comp_entry);
    rdx_refocus_entry_later();
}

static void on_comp_list_row(void *box, void *row, void *data) {
    (void)box;
    (void)data;
    const char *code = (const char *)g_object_get_data(row, "rdx-comp-code");
    if (code) rdx_comp_replace(code);
}

static void rdx_comp_ensure_popover(void) {
    if (g_rdx_comp_popover || !g_rdx_comp_entry) return;
    void *popover = gtk_popover_new();
    gtk_widget_set_parent(popover, g_rdx_comp_entry);
    gtk_popover_set_autohide(popover, 0);
    void *list = gtk_list_box_new();
    gtk_widget_add_css_class(list, "boxed-list");
    gtk_list_box_set_activate_on_single_click(list, 1);
    g_signal_connect_data(list, "row-activated", (BloodGCallback)on_comp_list_row, NULL, NULL, 0);
    void *sw = gtk_scrolled_window_new();
    gtk_scrolled_window_set_policy(sw, 2, 2);
    gtk_scrolled_window_set_max_content_height(sw, 220);
    gtk_scrolled_window_set_propagate_natural_height(sw, 1);
    gtk_scrolled_window_set_child(sw, list);
    gtk_popover_set_child(popover, sw);
    g_rdx_comp_popover = popover;
    g_rdx_comp_list = list;
}

static void rdx_comp_update(void) {
    if (g_rdx_comp_syncing || !g_rdx_comp_entry) return;
    const char *text = gtk_editable_get_text(g_rdx_comp_entry);
    if (!text) text = "";
    size_t len = strlen(text);
    size_t n = 0u;
    while (n < len) {
        char c = text[len - 1u - n];
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) n++;
        else break;
    }
    if (n == 0u) {
        rdx_comp_popdown();
        return;
    }
    char tok[64];
    size_t tn = n < sizeof tok - 1u ? n : sizeof tok - 1u;
    for (size_t i = 0; i < tn; i++) {
        char c = text[len - n + i];
        if (c >= 'A' && c <= 'Z') c = (char)(c + 32);
        tok[i] = c;
    }
    tok[tn] = '\0';
    const RdxCurrEntry *matches[256];
    int32_t nmatch = 0;
    for (int32_t i = 0; i < g_rdx_comp_ncurrs && nmatch < 256; i++) {
        RdxCurrEntry *c = &g_rdx_comp_currs[i];
        if (g_rdx_comp_show == 1 && !c->fav) continue;
        if (rdx_prefix_ci(c->code, tok) || rdx_prefix_ci(c->name, tok)) {
            matches[nmatch++] = c;
        }
    }
    if (nmatch == 0) {
        rdx_comp_popdown();
        return;
    }
    rdx_comp_ensure_popover();
    if (!g_rdx_comp_list) return;
    void *child = gtk_widget_get_first_child(g_rdx_comp_list);
    while (child) {
        void *next = gtk_widget_get_next_sibling(child);
        gtk_list_box_remove(g_rdx_comp_list, child);
        child = next;
    }
    g_rdx_comp_first[0] = '\0';
    for (int32_t i = 0; i < nmatch; i++) {
        const RdxCurrEntry *c = matches[i];
        if (i == 0) {
            strncpy(g_rdx_comp_first, c->code, sizeof g_rdx_comp_first - 1u);
            g_rdx_comp_first[sizeof g_rdx_comp_first - 1u] = '\0';
        }
        void *hbox = gtk_box_new(0, 10);
        gtk_widget_set_margin_top(hbox, 4);
        gtk_widget_set_margin_bottom(hbox, 4);
        gtk_widget_set_margin_start(hbox, 10);
        gtk_widget_set_margin_end(hbox, 10);
        void *code_lbl = gtk_label_new(c->code);
        gtk_widget_add_css_class(code_lbl, "result");
        gtk_box_append(hbox, code_lbl);
        char detail[192];
        if (g_rdx_comp_display == 1) {
            snprintf(detail, sizeof detail, "%s", c->symbol);
        } else {
            snprintf(detail, sizeof detail, "%s - %s", c->name, c->symbol);
        }
        void *detail_lbl = gtk_label_new(detail);
        gtk_label_set_xalign(detail_lbl, 0.0f);
        gtk_widget_set_hexpand(detail_lbl, 1);
        gtk_widget_add_css_class(detail_lbl, "dim-label");
        gtk_box_append(hbox, detail_lbl);
        void *row = gtk_list_box_row_new();
        gtk_list_box_row_set_child(row, hbox);
        gtk_list_box_row_set_activatable(row, 1);
        g_object_set_data_full(row, "rdx-comp-code", g_strdup(c->code), g_free);
        gtk_widget_set_visible(row, 1);
        gtk_list_box_append(g_rdx_comp_list, row);
    }
    GdkRectR rect;
    rect.width = 1;
    rect.height = 1;
    // Anchor at the caret, like the reference textview popover: the entry
    // text starts at x=14 after the strip padding; each 19px glyph advances
    // roughly 11px. The popover opens below the caret line (GTK_POS_BOTTOM).
    rect.x = 10 + (int)n * 11;
    if (rect.x < 0) rect.x = 0;
    rect.y = -4;
    gtk_popover_set_pointing_to(g_rdx_comp_popover, &rect);
    gtk_popover_set_position(g_rdx_comp_popover, 3); // GTK_POS_BOTTOM
    gtk_popover_popup(g_rdx_comp_popover);
    g_rdx_comp_visible = 1;
}

static void on_comp_changed(void *editable, void *data) {
    (void)editable;
    (void)data;
    rdx_comp_update();
}

static void on_comp_destroy(void *widget, void *data) {
    (void)data;
    if (widget == g_rdx_comp_entry) {
        g_rdx_comp_entry = NULL;
        g_rdx_comp_popover = NULL;
        g_rdx_comp_list = NULL;
        g_rdx_comp_visible = 0;
    }
}

static void rdx_entry_insert_here(const char *s) {
    if (!g_rdx_comp_entry || !s) return;
    int sel_s = 0;
    int sel_e = 0;
    int pos = gtk_editable_get_position(g_rdx_comp_entry);
    if (gtk_editable_get_selection_bounds(g_rdx_comp_entry, &sel_s, &sel_e) && sel_s != sel_e) {
        gtk_editable_delete_text(g_rdx_comp_entry, sel_s, sel_e);
        pos = sel_s;
    }
    gtk_editable_insert_text(g_rdx_comp_entry, s, -1, &pos);
    gtk_editable_select_region(g_rdx_comp_entry, pos, pos);
}

// Insert a bracket pair at the caret, replacing a selection and leaving the
// caret between the two chars (reference EntryController.insert_at_caret
// with caret_back = 1: () / [] / || / floor-ceiling pairs).
static void rdx_entry_insert_pair(const char *pair) {
    if (!g_rdx_comp_entry || !pair) return;
    int sel_s = 0;
    int sel_e = 0;
    int pos = gtk_editable_get_position(g_rdx_comp_entry);
    if (gtk_editable_get_selection_bounds(g_rdx_comp_entry, &sel_s, &sel_e) && sel_s != sel_e) {
        gtk_editable_delete_text(g_rdx_comp_entry, sel_s, sel_e);
        pos = sel_s;
    }
    gtk_editable_insert_text(g_rdx_comp_entry, pair, -1, &pos);
    int n = rdx_char_count(pair);
    int caret = pos - (n > 0 ? 1 : 0);
    if (caret < 0) caret = 0;
    gtk_editable_select_region(g_rdx_comp_entry, caret, caret);
}

// Apply a deferred calc-entry caret restoration before the next key event so
// fast keypad-then-keyboard input lands at the intended boundary.
static void rdx_flush_calc_caret(void) {
    if (!g_rdx_comp_entry || g_caret_pos < 0) return;
    const char *text = gtk_editable_get_text(g_rdx_comp_entry);
    int p = rdx_clamp_pos(text ? text : "", (int)g_caret_pos);
    gtk_editable_set_position(g_rdx_comp_entry, p);
    gtk_editable_select_region(g_rdx_comp_entry, p, p);
    g_caret_pos = -1;
}

extern int gtk_entry_grab_focus_without_selecting(void *entry);
static int32_t g_rdx_focus_target = 0; // 0 main entry, 1 conversion top value

static int rdx_refocus_entry_cb(void *data) {
    (void)data;
    if (!gtk_is_initialized()) return 0;
    void *main_btn = NULL;
    void *mode_btn = NULL;
    void *root = rdx_find_root(&main_btn, &mode_btn);
    if (!root) return 0;
    if (g_rdx_focus_target == 1) {
        void *cval = rdx_find_class(root, "conv-top-value");
        if (cval) {
            gtk_entry_grab_focus_without_selecting(cval);
            const char *t = gtk_editable_get_text(cval);
            int n = 0;
            if (t) {
                for (const char *p = t; *p; p++) {
                    if (((unsigned char)*p & 0xC0u) != 0x80u) n++;
                }
            }
            gtk_editable_set_position(cval, n);
            return 0;
        }
    }
    void *entry = rdx_find_class(root, "entry-text");
    if (!entry) return 0;
    gtk_entry_grab_focus_without_selecting(entry);
    const char *t = gtk_editable_get_text(entry);
    int n = 0;
    if (t) {
        for (const char *p = t; *p; p++) {
            if (((unsigned char)*p & 0xC0u) != 0x80u) n++;
        }
    }
    gtk_editable_set_position(entry, n);
    rdx_comp_attach();
    return 0;
}

static void rdx_refocus_entry_later(void) {
    g_rdx_focus_target = 0;
    g_timeout_add(30u, rdx_refocus_entry_cb, NULL);
}

static void rdx_refocus_mode_later(void) {
    g_rdx_focus_target = (g_rdx_mode == 4) ? 1 : 0;
    g_timeout_add(40u, rdx_refocus_entry_cb, NULL);
}


static int on_entry_key(void *ctrl, unsigned int keyval, unsigned int keycode,
                        unsigned int state, void *data) {
    (void)ctrl;
    (void)keycode;
    (void)data;
    if (!g_rdx_comp_entry) return 0;
    if (g_rdx_err_sel_active) {
        int sb = 0, se = 0;
        if (gtk_editable_get_selection_bounds(g_rdx_comp_entry, &sb, &se) && sb != se) {
            const char *t = gtk_editable_get_text(g_rdx_comp_entry);
            int n = 0;
            if (t) {
                for (const char *p = t; *p; p++) {
                    if (((unsigned char)*p & 0xC0u) != 0x80u) n++;
                }
            }
            gtk_editable_set_position(g_rdx_comp_entry, n);
            gtk_editable_select_region(g_rdx_comp_entry, n, n);
        }
        g_rdx_err_sel_active = 0;
    }
    unsigned int mods = state & (1u | 4u | 8u);
    if (keyval == 0xffe1u || keyval == 0xffe2u || keyval == 0xffe3u || keyval == 0xffe4u ||
        keyval == 0xffe5u || keyval == 0xffe6u || keyval == 0xffe7u || keyval == 0xffe8u ||
        keyval == 0xffe9u || keyval == 0xffeau || keyval == 0xffebu || keyval == 0xffecu) {
        return 0;
    }
    rdx_flush_calc_caret();
    int was_star = g_rdx_last_star;
    g_rdx_last_star = 0;
    if (g_rdx_comp_visible && mods == 0u) {
        if (keyval == 0xff09u) { // Tab accepts highlighted suggestion
            if (g_rdx_comp_first[0]) rdx_comp_replace(g_rdx_comp_first);
            else rdx_comp_popdown();
            return 1;
        }
        if (keyval == 0xff1bu) { // Escape dismisses leaving typed text
            rdx_comp_popdown();
            return 1;
        }
    }
    if (keyval == 0xff1bu && mods == 0u) { // Escape: dismiss completion, clear selection, else clear entry
        int s = 0;
        int e = 0;
        if (gtk_editable_get_selection_bounds(g_rdx_comp_entry, &s, &e) && s != e) {
            int caret = gtk_editable_get_position(g_rdx_comp_entry);
            gtk_editable_set_position(g_rdx_comp_entry, caret);
            gtk_editable_select_region(g_rdx_comp_entry, caret, caret);
            return 1;
        }
        if (g_rdx_app) g_action_group_activate_action(g_rdx_app, "calc-clear", NULL);
        rdx_refocus_entry_later();
        return 1;
    }
    // Up on an empty entry in Keyboard mode recalls the last result once
    // (docs/08 §3); the declarative Alt+Left/Right accels handle cycling.
    if (keyval == 0xff52u && mods == 0u && g_rdx_mode == 5) {
        const char *cur0 = gtk_editable_get_text(g_rdx_comp_entry);
        if (!cur0 || !*cur0) {
            if (g_rdx_app) g_action_group_activate_action(g_rdx_app, "hist-recall", NULL);
            return 1;
        }
    }
    unsigned int kv = keyval;
    if (kv >= 'A' && kv <= 'Z') kv += 32u;
    if (keyval == '*' || keyval == 0xffaau) {
        if (mods == 0u || mods == 1u) {
            if (was_star) {
                const char *text = gtk_editable_get_text(g_rdx_comp_entry);
                int pos = gtk_editable_get_position(g_rdx_comp_entry);
                size_t end_off = rdx_char_to_byte(text, pos);
                if (pos > 0 && end_off >= 2u &&
                    (unsigned char)text[end_off - 2u] == 0xC3u &&
                    (unsigned char)text[end_off - 1u] == 0x97u) {
                    gtk_editable_delete_text(g_rdx_comp_entry, pos - 1, pos);
                    int p2 = pos - 1;
                    gtk_editable_insert_text(g_rdx_comp_entry, "^", -1, &p2);
                    gtk_editable_select_region(g_rdx_comp_entry, p2, p2);
                }
            } else {
                rdx_entry_insert_here("×");
            }
            g_rdx_last_star = 1;
            return 1;
        }
    }
    if ((keyval == '/' || keyval == 0xffafu) && mods == 0u) {
        rdx_entry_insert_here("÷");
        return 1;
    }
    if (mods == 4u || mods == 5u) { // Ctrl combos (plus Shift for redo)
        if (kv == 'z') {
            if (g_rdx_app) {
                g_action_group_activate_action(g_rdx_app, (mods & 1u) ? "redo" : "undo", NULL);
            }
            return 1;
        }
        if (mods == 4u) {
            if (kv == 'r') { rdx_entry_insert_here("√"); return 1; }
            if (kv == 'i') { rdx_entry_insert_here("⁻¹"); return 1; }
            if (kv == 'p') { rdx_entry_insert_here("π"); return 1; }
            if (kv == 't') { rdx_entry_insert_here("τ"); return 1; }
            if (kv == 'e') {
                rdx_entry_insert_here("×10");
                g_rdx_super_mode = 1;
                g_rdx_sub_mode = 0;
                if (g_rdx_app) g_action_group_activate_action(g_rdx_app, "arm-super", NULL);
                return 1;
            }
            if (keyval == '\'') { rdx_entry_insert_here("°"); return 1; }
            if (keyval == '2') { rdx_entry_insert_here("²"); return 1; }
            if (keyval == '-') { rdx_entry_insert_here("⁻"); return 1; }
            if (keyval >= '0' && keyval <= '9') {
                static const char *sup[10] = { "⁰", "¹", "²", "³", "⁴", "⁵", "⁶", "⁷", "⁸", "⁹" };
                rdx_entry_insert_here(sup[keyval - '0']);
                return 1;
            }
            if (keyval == '[') {
                rdx_entry_insert_pair("⌈⌉");
                return 1;
            }
        }
    }
    if (mods == 8u) { // Alt combos
        if (keyval >= '0' && keyval <= '9') {
            static const char *sub[10] = { "₀", "₁", "₂", "₃", "₄", "₅", "₆", "₇", "₈", "₉" };
            rdx_entry_insert_here(sub[keyval - '0']);
            return 1;
        }
        if (keyval == '[') {
            rdx_entry_insert_pair("⌊⌋");
            return 1;
        }
    }
    // Armed ↑n / ↓n / Ctrl+E modes map typed ASCII digits to glyphs.
    if (mods == 0u && keyval >= '0' && keyval <= '9' && (g_rdx_super_mode || g_rdx_sub_mode)) {
        static const char *sup[10] = { "⁰", "¹", "²", "³", "⁴", "⁵", "⁶", "⁷", "⁸", "⁹" };
        static const char *sub[10] = { "₀", "₁", "₂", "₃", "₄", "₅", "₆", "₇", "₈", "₉" };
        rdx_entry_insert_here(g_rdx_super_mode ? sup[keyval - '0'] : sub[keyval - '0']);
        return 1;
    }
    // ']' skips over a pending ⌋ / ⌉ closer (reference auto-pair skip).
    if (keyval == ']' && mods == 0u) {
        const char *text = gtk_editable_get_text(g_rdx_comp_entry);
        int pos = gtk_editable_get_position(g_rdx_comp_entry);
        if (text && pos >= 0) {
            size_t len = strlen(text);
            size_t off = rdx_char_to_byte(text, pos);
            int chars = rdx_char_count(text);
            if (pos <= chars && off + 3u <= len
                && (unsigned char)text[off] == 0xE2u
                && (unsigned char)text[off + 1u] == 0x8Cu
                && ((unsigned char)text[off + 2u] == 0x8Bu || (unsigned char)text[off + 2u] == 0x89u)) {
                int np = pos + 1;
                gtk_editable_set_position(g_rdx_comp_entry, np);
                gtk_editable_select_region(g_rdx_comp_entry, np, np);
                if (rdx_trace_enabled()) {
                    fprintf(stderr, "DBG-SKIP-CLOSER pos=%d text=%s\n", np, text);
                }
                return 1;
            }
        }
    }
    if ((keyval == 0xff0du || keyval == 0xff8du) && mods == 0u) {
        if (g_rdx_app) g_action_group_activate_action(g_rdx_app, "calc-equals", NULL);
        rdx_refocus_entry_later();
        return 1;
    }
    if (keyval == '=' && mods == 0u) {
        if (g_rdx_app) g_action_group_activate_action(g_rdx_app, "calc-equals", NULL);
        rdx_refocus_entry_later();
        return 1;
    }
    return 0;
}

static void rdx_comp_attach(void) {
    if (!gtk_is_initialized()) return;
    void *main_btn = NULL;
    void *mode_btn = NULL;
    void *root = rdx_find_root(&main_btn, &mode_btn);
    void *entry = root ? rdx_find_class(root, "entry-text") : NULL;
    if (!entry) {
        g_rdx_comp_entry = NULL;
        g_rdx_comp_popover = NULL;
        g_rdx_comp_list = NULL;
        g_rdx_comp_visible = 0;
        return;
    }
    if (g_rdx_comp_entry == entry && g_object_get_data(entry, "rdx-entry-hooked")) {
        return;
    }
    g_rdx_comp_entry = entry;
    g_rdx_comp_popover = NULL;
    g_rdx_comp_list = NULL;
    g_rdx_comp_visible = 0;
    g_rdx_last_star = 0;
    g_object_set_data(entry, "rdx-entry-hooked", (void *)(uintptr_t)1u);
    g_signal_connect_data(entry, "changed", (BloodGCallback)on_comp_changed, NULL, NULL, 0);
    g_signal_connect_data(entry, "destroy", (BloodGCallback)on_comp_destroy, NULL, NULL, 0);
    void *ctl = gtk_event_controller_key_new();
    gtk_event_controller_set_propagation_phase(ctl, 1); // GTK_PHASE_CAPTURE
    g_signal_connect_data(ctl, "key-pressed", (BloodGCallback)on_entry_key, NULL, NULL, 0);
    gtk_widget_add_controller(entry, ctl);
    // Reference presents the window with keyboard focus in the entry (caret
    // visible at startup). Grab immediately when possible and defer until
    // the window is mapped; also keep the history list from taking focus
    // (which would auto-select its first row and load it into the entry).
    gtk_widget_grab_focus(entry);
    void *main_btn2 = NULL;
    void *mode_btn2 = NULL;
    void *root2 = rdx_find_root(&main_btn2, &mode_btn2);
    rdx_disable_history_focus(root2);
    rdx_refocus_entry_later();
}

void blood_radix_sync_completion(const char *data) {
    if (!data) data = "";
    if (strcmp(g_rdx_comp_raw, data) == 0) {
        rdx_comp_attach();
        return;
    }
    strncpy(g_rdx_comp_raw, data, sizeof(g_rdx_comp_raw) - 1u);
    g_rdx_comp_raw[sizeof(g_rdx_comp_raw) - 1u] = '\0';
    char favs[256][8];
    int32_t nfavs = 0;
    g_rdx_comp_ncurrs = 0;
    g_rdx_comp_show = 0;
    g_rdx_comp_display = 0;
    size_t total = strlen(g_rdx_comp_raw);
    size_t start = 0u;
    while (start <= total) {
        size_t end = start;
        while (end < total && g_rdx_comp_raw[end] != '\n') end++;
        if (end > start) {
            const char *line = g_rdx_comp_raw + start;
            size_t len = end - start;
            char tag[4];
            rdx_copy_field(line, len, 0, tag, sizeof tag);
            if (strcmp(tag, "V") == 0) {
                g_rdx_comp_show = rdx_to_int_field(line, len, 1);
                g_rdx_comp_display = rdx_to_int_field(line, len, 2);
            } else if (strcmp(tag, "F") == 0) {
                if (nfavs < 256) rdx_copy_field(line, len, 1, favs[nfavs++], 8u);
            } else if (strcmp(tag, "C") == 0) {
                if (g_rdx_comp_ncurrs < 256) {
                    RdxCurrEntry *c = &g_rdx_comp_currs[g_rdx_comp_ncurrs++];
                    rdx_copy_field(line, len, 1, c->code, sizeof c->code);
                    rdx_copy_field(line, len, 2, c->name, sizeof c->name);
                    rdx_copy_field(line, len, 3, c->symbol, sizeof c->symbol);
                    c->fav = 0;
                    for (int32_t i = 0; i < nfavs; i++) {
                        if (strcmp(favs[i], c->code) == 0) { c->fav = 1; break; }
                    }
                }
            }
        }
        if (end >= total) break;
        start = end + 1u;
    }
    qsort(g_rdx_comp_currs, (size_t)g_rdx_comp_ncurrs, sizeof(RdxCurrEntry), rdx_comp_cmp);
    rdx_comp_attach();
    if (g_rdx_comp_entry) rdx_comp_update();
}

// ---------------------------------------------------------------------------
// Conversion pane selectors: flat category/unit dropdowns with a search
// field on long lists (docs/06 §4), selection routed back to Blood through
// the "conv-pick" hidden action + payload pull. Also: entry caret restore
// after undo/redo/history recall, and history auto-scroll to the newest row.
// ---------------------------------------------------------------------------
extern void *gtk_scrolled_window_get_vadjustment(void *sw);
extern double gtk_adjustment_get_upper(void *adj);
extern void gtk_adjustment_set_value(void *adj, double value);

#define RDX_CONV_MAX_UNITS 256
struct RdxConvCtx {
    int32_t kind; // 0 category, 1 from unit (row 0), 2 to unit (row 1)
    void *popover;
    void *list;
    void *search;
};

static char g_conv_cats[14][96];
static int32_t g_conv_ncats = 0;
static char g_conv_units[RDX_CONV_MAX_UNITS][128];
static int32_t g_conv_nunits = 0;
static int32_t g_conv_sel_cat = 0;
static int32_t g_conv_sel_from = 0;
static int32_t g_conv_sel_to = 0;
static char g_conv_raw[20000] = "";
static char g_conv_pending[320] = "";
static int32_t g_conv_pending_set = 0;
static char g_conv_search_ph[96] = "Search...";

// Superscript/subscript entry modes synced from Blood state (↑n/↓n and
// Ctrl+E); keyboard digit input is mapped to glyphs while armed.
void blood_radix_set_input_modes(int32_t sup, int32_t sub) {
    g_rdx_super_mode = sup ? 1 : 0;
    g_rdx_sub_mode = sub ? 1 : 0;
}

static void rdx_conv_fill(struct RdxConvCtx *ctx, const char *filter) {
    if (!ctx || !ctx->list) return;
    rdx_pick_clear_list(ctx->list);
    int32_t n = ctx->kind == 0 ? g_conv_ncats : g_conv_nunits;
    for (int32_t i = 0; i < n; i++) {
        const char *name = ctx->kind == 0 ? g_conv_cats[i] : g_conv_units[i];
        if (filter && *filter && !rdx_contains_ci(name, filter)) continue;
        void *row = gtk_list_box_row_new();
        void *box = gtk_box_new(0, 8);
        gtk_widget_set_margin_start(box, 10);
        gtk_widget_set_margin_end(box, 10);
        gtk_widget_set_margin_top(box, 4);
        gtk_widget_set_margin_bottom(box, 4);
        void *lbl = gtk_label_new(name ? name : "");
        gtk_label_set_xalign(lbl, 0.0f);
        gtk_box_append(box, lbl);
        int32_t selected = (ctx->kind == 0 && i == g_conv_sel_cat)
            || (ctx->kind == 1 && i == g_conv_sel_from)
            || (ctx->kind == 2 && i == g_conv_sel_to);
        if (selected && !(filter && *filter)) {
            void *check = gtk_image_new_from_icon_name("object-select-symbolic");
            gtk_box_append(box, check);
        }
        gtk_list_box_row_set_child(row, box);
        gtk_list_box_row_set_activatable(row, 1);
        g_object_set_data(row, "rdx-real-idx", (void *)(uintptr_t)i);
        gtk_list_box_append(ctx->list, row);
    }
}

static void on_conv_search_changed(void *search, void *data) {
    struct RdxConvCtx *ctx = (struct RdxConvCtx *)data;
    const char *q = search ? gtk_editable_get_text(search) : "";
    rdx_conv_fill(ctx, q ? q : "");
}

static void on_conv_row_activated(void *box, void *row, void *data) {
    (void)box;
    struct RdxConvCtx *ctx = (struct RdxConvCtx *)data;
    if (!ctx || !row) return;
    int32_t real = (int32_t)(uintptr_t)g_object_get_data(row, "rdx-real-idx");
    if (real < 0) return;
    if (ctx->kind == 0) {
        snprintf(g_conv_pending, sizeof g_conv_pending, "C\t%d", real);
    } else {
        int32_t urow = ctx->kind == 1 ? 0 : 1;
        snprintf(g_conv_pending, sizeof g_conv_pending, "U\t%d\t%d", urow, real);
    }
    g_conv_pending_set = 1;
    if (ctx->popover) gtk_popover_popdown(ctx->popover);
    if (g_rdx_app) g_action_group_activate_action(g_rdx_app, "conv-pick", NULL);
}

static void on_conv_map(void *popover, void *data) {
    (void)popover;
    struct RdxConvCtx *ctx = (struct RdxConvCtx *)data;
    if (!ctx) return;
    int32_t n = ctx->kind == 0 ? g_conv_ncats : g_conv_nunits;
    int32_t long_list = ctx->kind != 0 && n > 10;
    if (ctx->search) {
        gtk_widget_set_visible(ctx->search, long_list);
        gtk_editable_set_text(ctx->search, "");
        if (long_list) gtk_widget_grab_focus(ctx->search);
    }
    rdx_conv_fill(ctx, "");
}

void blood_radix_sync_conv(const char *data) {
    if (!data) data = "";
    rdx_conv_attach();
    if (strcmp(g_conv_raw, data) == 0) return;
    strncpy(g_conv_raw, data, sizeof g_conv_raw - 1u);
    g_conv_raw[sizeof g_conv_raw - 1u] = '\0';
    g_conv_ncats = 0;
    g_conv_nunits = 0;
    g_conv_sel_cat = 0;
    g_conv_sel_from = 0;
    g_conv_sel_to = 0;
    g_conv_search_ph[0] = '\0';
    size_t total = strlen(data);
    size_t start = 0u;
    while (start <= total) {
        size_t end = start;
        while (end < total && data[end] != '\n') end++;
        if (end > start) {
            const char *line = data + start;
            size_t len = end - start;
            char tag[4];
            rdx_copy_field(line, len, 0, tag, sizeof tag);
            if (strcmp(tag, "H") == 0) {
                g_conv_sel_cat = rdx_to_int_field(line, len, 1);
                g_conv_sel_from = rdx_to_int_field(line, len, 2);
                g_conv_sel_to = rdx_to_int_field(line, len, 3);
            } else if (strcmp(tag, "C") == 0 && g_conv_ncats < 14) {
                rdx_copy_field(line, len, 1, g_conv_cats[g_conv_ncats], sizeof g_conv_cats[0]);
                g_conv_ncats++;
            } else if (strcmp(tag, "U") == 0 && g_conv_nunits < RDX_CONV_MAX_UNITS) {
                rdx_copy_field(line, len, 1, g_conv_units[g_conv_nunits], sizeof g_conv_units[0]);
                g_conv_nunits++;
            } else if (strcmp(tag, "S") == 0) {
                rdx_copy_field(line, len, 1, g_conv_search_ph, sizeof g_conv_search_ph);
            }
        }
        if (end >= total) break;
        start = end + 1u;
    }
    if (g_rdx_conv_cat_action) {
        char catbuf[16];
        snprintf(catbuf, sizeof catbuf, "%d", (int)g_conv_sel_cat);
        rdx_set_action_state(g_rdx_conv_cat_action, catbuf);
    }
}

void blood_radix_open_conv(int32_t kind) {
    if (!gtk_is_initialized()) return;
    void *main_btn = NULL;
    void *mode_btn = NULL;
    void *root = rdx_find_root(&main_btn, &mode_btn);
    if (!root) return;
    const char *cls = kind == 0 ? "conv-cat" : (kind == 1 ? "conv-unit-0" : "conv-unit-1");
    void *btn = rdx_find_class(root, cls);
    if (!btn) return;
    if (kind == 0) {
        void *pop0 = g_object_get_data(btn, "rdx-conv-pop");
        if (!pop0) {
            void *menu = g_menu_new();
            for (int32_t i = 0; i < g_conv_ncats && i < 14; i++) {
                void *item = g_menu_item_new(g_conv_cats[i], NULL);
                char idxbuf[16];
                snprintf(idxbuf, sizeof idxbuf, "%d", (int)i);
                g_menu_item_set_action_and_target_value(item, "app.radix-conv-cat",
                                                        g_variant_new_string(idxbuf));
                g_menu_append_item(menu, item);
                g_object_unref(item);
            }
            pop0 = gtk_popover_menu_new_from_model(menu);
            g_object_unref(menu);
            if (!pop0) return;
            gtk_widget_set_parent(pop0, btn);
            gtk_popover_set_offset(pop0, 110, 0);
            g_object_set_data(btn, "rdx-conv-pop", pop0);
        }
        gtk_popover_popup(pop0);
        return;
    }
    struct RdxConvCtx *ctx = (struct RdxConvCtx *)g_object_get_data(btn, "rdx-conv-ctx");
    void *pop = g_object_get_data(btn, "rdx-conv-pop");
    if (!ctx || !pop) {
        ctx = (struct RdxConvCtx *)calloc(1u, sizeof *ctx);
        if (!ctx) return;
        ctx->kind = kind;
        pop = gtk_popover_new();
        gtk_widget_set_parent(pop, btn);
        gtk_widget_set_halign(pop, 1); // GTK_ALIGN_START
        gtk_popover_set_offset(pop, -7, 0);
        void *vbox = gtk_box_new(1, 6);
        gtk_widget_set_margin_start(vbox, 8);
        gtk_widget_set_margin_end(vbox, 8);
        gtk_widget_set_margin_top(vbox, 8);
        gtk_widget_set_margin_bottom(vbox, 8);
        void *search = gtk_search_entry_new();
        gtk_search_entry_set_placeholder_text(search, g_conv_search_ph[0] ? g_conv_search_ph : "Search...");
        ctx->search = search;
        void *list = gtk_list_box_new();
        gtk_widget_add_css_class(list, "boxed-list");
        gtk_list_box_set_activate_on_single_click(list, 1);
        ctx->list = list;
        void *sw = gtk_scrolled_window_new();
        gtk_scrolled_window_set_policy(sw, 2, 1); // hscroll Never, vscroll Automatic
        gtk_scrolled_window_set_child(sw, list);
        gtk_widget_set_size_request(sw, 290, 280);
        gtk_box_append(vbox, search);
        gtk_box_append(vbox, sw);
        gtk_popover_set_child(pop, vbox);
        ctx->popover = pop;
        g_signal_connect_data(search, "search-changed", (BloodGCallback)on_conv_search_changed, ctx, NULL, 0);
        g_signal_connect_data(list, "row-activated", (BloodGCallback)on_conv_row_activated, ctx, NULL, 0);
        g_signal_connect_data(pop, "map", (BloodGCallback)on_conv_map, ctx, NULL, 0);
        g_object_set_data_full(pop, "rdx-conv-ctx", ctx, free);
        g_object_set_data(btn, "rdx-conv-pop", pop);
        g_object_set_data(btn, "rdx-conv-ctx", ctx);
    }
    if (ctx->search) {
        gtk_search_entry_set_placeholder_text(ctx->search, g_conv_search_ph[0] ? g_conv_search_ph : "Search...");
    }
    rdx_conv_fill(ctx, "");
    int32_t n = kind == 0 ? g_conv_ncats : g_conv_nunits;
    if (ctx->search) gtk_widget_set_visible(ctx->search, kind != 0 && n > 10);
    gtk_popover_popup(pop);
}

int64_t blood_radix_take_conv_pick(uint8_t *out, size_t cap) {
    if (!g_conv_pending_set || !out) return -1;
    size_t n = strlen(g_conv_pending);
    if (n > cap) n = cap;
    memcpy(out, g_conv_pending, n);
    g_conv_pending_set = 0;
    g_conv_pending[0] = '\0';
    return (int64_t)n;
}

// ---- Conversion value entries: caret/selection tracking + insertion state ----
static void *g_conv_entries[2] = { NULL, NULL };
static int32_t g_conv_attach_scheduled = 0;

// Under bare Xvfb gtk_widget_has_focus can stay false even though the entry
// owns keyboard focus; consult the toplevel's focus widget (walking parents
// in case GTK focuses an internal child).
static int rdx_conv_entry_focused(void *entry) {
    if (!entry) return 0;
    if (gtk_widget_has_focus(entry)) return 1;
    void *main_btn = NULL;
    void *mode_btn = NULL;
    void *root = rdx_find_root(&main_btn, &mode_btn);
    if (!root) return 0;
    void *f = gtk_root_get_focus(root);
    void *w = f;
    int guard = 0;
    while (w && guard < 16) {
        if (w == entry) return 1;
        w = gtk_widget_get_parent(w);
        guard++;
    }
    return 0;
}

static void rdx_conv_capture_row(int row) {
    if (row < 0 || row > 1) return;
    void *e = g_conv_entries[row];
    if (!e) return;
    const char *text = gtk_editable_get_text(e);
    int caret = rdx_clamp_pos(text ? text : "", gtk_editable_get_position(e));
    int s = caret;
    int se = caret;
    if (gtk_editable_get_selection_bounds(e, &s, &se)) {
        s = rdx_clamp_pos(text ? text : "", s);
        se = rdx_clamp_pos(text ? text : "", se);
        if (s > se) { int t = s; s = se; se = t; }
    } else {
        s = caret;
        se = caret;
    }
    g_conv_last_row = row;
    g_conv_last_caret = caret;
    g_conv_last_sel_s = s;
    g_conv_last_sel_e = se;
}

static void on_conv_entry_state(void *obj, void *pspec, void *data) {
    (void)pspec;
    int row = (int)(intptr_t)data - 1;
    if (!obj || row < 0 || row > 1) return;
    if (rdx_conv_entry_focused(obj) || g_conv_last_row == row) {
        rdx_conv_capture_row(row);
    }
}

static void on_conv_entry_changed(void *editable, void *data) {
    int row = (int)(intptr_t)data - 1;
    if (!editable || row < 0 || row > 1) return;
    if (rdx_trace_enabled()) {
        const char *t = gtk_editable_get_text(editable);
        fprintf(stderr, "DBG-CONV-TEXT row=%d text=%s\n", row, t ? t : "");
    }
    if (rdx_conv_entry_focused(editable)) rdx_conv_capture_row(row);
}

static int on_conv_entry_key(void *ctrl, unsigned int keyval, unsigned int keycode,
                             unsigned int state, void *data) {
    (void)ctrl;
    (void)keyval;
    (void)keycode;
    (void)state;
    int row = (int)(intptr_t)data - 1;
    if (row >= 0 && row <= 1 && g_conv_caret_row == row && g_conv_caret_pos >= 0) {
        if (row == 0 || row == 1) {
            void *e = g_conv_entries[row];
            if (e) {
                const char *t = gtk_editable_get_text(e);
                int p = rdx_clamp_pos(t ? t : "", g_conv_caret_pos);
                gtk_editable_set_position(e, p);
                gtk_editable_select_region(e, p, p);
                g_conv_last_row = row;
                g_conv_last_caret = p;
                g_conv_last_sel_s = p;
                g_conv_last_sel_e = p;
                g_conv_caret_row = -1;
                g_conv_caret_pos = -1;
            }
        }
    }
    return 0;
}

static void rdx_conv_attach(void);

static int rdx_conv_attach_retry_cb(void *data) {
    (void)data;
    g_conv_attach_scheduled = 0;
    rdx_conv_attach();
    return 0;
}

static void rdx_conv_attach(void) {
    if (!gtk_is_initialized()) {
        if (g_rdx_mode == 4 && !g_conv_attach_scheduled) {
            g_conv_attach_scheduled = 1;
            g_timeout_add(50u, rdx_conv_attach_retry_cb, NULL);
        }
        return;
    }
    void *main_btn = NULL;
    void *mode_btn = NULL;
    void *root = rdx_find_root(&main_btn, &mode_btn);
    if (!root) {
        g_conv_entries[0] = NULL;
        g_conv_entries[1] = NULL;
        if (g_rdx_mode == 4 && !g_conv_attach_scheduled) {
            g_conv_attach_scheduled = 1;
            g_timeout_add(50u, rdx_conv_attach_retry_cb, NULL);
        }
        return;
    }
    const char *classes[2] = { "conv-value-0", "conv-value-1" };
    int found = 0;
    for (int i = 0; i < 2; i++) {
        void *entry = rdx_find_class(root, classes[i]);
        g_conv_entries[i] = entry;
        if (!entry) continue;
        found++;
        g_object_set_data(entry, "rdx-conv-row", (void *)(intptr_t)(i + 1));
        if (!g_object_get_data(entry, "rdx-conv-hooked")) {
            g_object_set_data(entry, "rdx-conv-hooked", (void *)(intptr_t)1);
            g_signal_connect_data(entry, "notify::has-focus",
                                  (BloodGCallback)on_conv_entry_state,
                                  (void *)(intptr_t)(i + 1), NULL, 0);
            g_signal_connect_data(entry, "notify::cursor-position",
                                  (BloodGCallback)on_conv_entry_state,
                                  (void *)(intptr_t)(i + 1), NULL, 0);
            g_signal_connect_data(entry, "notify::selection-bound",
                                  (BloodGCallback)on_conv_entry_state,
                                  (void *)(intptr_t)(i + 1), NULL, 0);
            g_signal_connect_data(entry, "changed",
                                  (BloodGCallback)on_conv_entry_changed,
                                  (void *)(intptr_t)(i + 1), NULL, 0);
            void *ctl = gtk_event_controller_key_new();
            gtk_event_controller_set_propagation_phase(ctl, 1); // GTK_PHASE_CAPTURE
            g_signal_connect_data(ctl, "key-pressed", (BloodGCallback)on_conv_entry_key,
                                  (void *)(intptr_t)(i + 1), NULL, 0);
            gtk_widget_add_controller(entry, ctl);
        }
        if (rdx_conv_entry_focused(entry)) rdx_conv_capture_row(i);
    }
    if (g_rdx_mode == 4 && found < 2 && !g_conv_attach_scheduled) {
        g_conv_attach_scheduled = 1;
        g_timeout_add(50u, rdx_conv_attach_retry_cb, NULL);
    }
}

int64_t blood_radix_calc_edit_state(uint8_t *out, size_t cap) {
    if (!gtk_is_initialized() || !out || cap < 8u) return -1;
    void *main_btn = NULL;
    void *mode_btn = NULL;
    void *root = rdx_find_root(&main_btn, &mode_btn);
    void *entry = root ? rdx_find_class(root, "entry-text") : NULL;
    if (!entry) return -1;
    const char *text = gtk_editable_get_text(entry);
    const char *t = text ? text : "";
    int caret = 0;
    int s = 0;
    int se = 0;
    if (g_caret_pos >= 0) {
        caret = rdx_clamp_pos(t, (int)g_caret_pos);
        s = caret;
        se = caret;
    } else {
        caret = rdx_clamp_pos(t, gtk_editable_get_position(entry));
        if (gtk_editable_get_selection_bounds(entry, &s, &se)) {
            s = rdx_clamp_pos(t, s);
            se = rdx_clamp_pos(t, se);
            if (s > se) { int tmp = s; s = se; se = tmp; }
        } else {
            s = caret;
            se = caret;
        }
    }
    if (rdx_trace_enabled()) {
        fprintf(stderr, "DBG-CALC-EDIT caret=%d sel=%d..%d text=%s\n", caret, s, se, t);
    }
    int l = snprintf((char *)out, cap, "%d\t%d\t%d", caret, s, se);
    if (l < 0 || (size_t)l >= cap) return -1;
    return (int64_t)l;
}

int64_t blood_radix_conv_edit_state(int32_t hint, uint8_t *out, size_t cap) {
    if (!gtk_is_initialized() || !out || cap < 8u) return -1;
    rdx_conv_attach();
    int row = (hint == 1) ? 1 : 0;
    if (g_conv_entries[0] && rdx_conv_entry_focused(g_conv_entries[0])) row = 0;
    else if (g_conv_entries[1] && rdx_conv_entry_focused(g_conv_entries[1])) row = 1;
    else if (g_conv_last_row >= 0 && g_conv_last_row <= 1 && g_conv_entries[g_conv_last_row]) row = g_conv_last_row;
    else if (!g_conv_entries[row]) {
        if (g_conv_entries[0]) row = 0;
        else if (g_conv_entries[1]) row = 1;
        else return -1;
    }
    void *entry = g_conv_entries[row];
    if (!entry) return -1;
    const char *text = gtk_editable_get_text(entry);
    const char *t = text ? text : "";
    int caret = 0;
    int s = 0;
    int se = 0;
    if (g_conv_caret_row == row && g_conv_caret_pos >= 0) {
        caret = rdx_clamp_pos(t, g_conv_caret_pos);
        s = caret;
        se = caret;
    } else if (rdx_conv_entry_focused(entry)) {
        rdx_conv_capture_row(row);
        caret = g_conv_last_caret;
        s = g_conv_last_sel_s;
        se = g_conv_last_sel_e;
    } else if (g_conv_last_row == row) {
        caret = rdx_clamp_pos(t, g_conv_last_caret);
        s = rdx_clamp_pos(t, g_conv_last_sel_s);
        se = rdx_clamp_pos(t, g_conv_last_sel_e);
        if (s > se) { int tmp = s; s = se; se = tmp; }
    } else {
        int n = rdx_char_count(t);
        caret = n;
        s = n;
        se = n;
    }
    if (rdx_trace_enabled()) {
        fprintf(stderr, "DBG-CONV-EDIT row=%d caret=%d sel=%d..%d text=%s\n",
                row, caret, s, se, t);
    }
    int l = snprintf((char *)out, cap, "%d\t%d\t%d\t%d", row, caret, s, se);
    if (l < 0 || (size_t)l >= cap) return -1;
    return (int64_t)l;
}

static int rdx_apply_conv_caret_cb(void *data) {
    (void)data;
    g_conv_caret_scheduled = 0;
    if (g_conv_caret_row < 0 || g_conv_caret_pos < 0) return 0;
    int row = g_conv_caret_row;
    int pos = g_conv_caret_pos;
    rdx_conv_attach();
    void *entry = (row >= 0 && row <= 1) ? g_conv_entries[row] : NULL;
    if (entry) {
        const char *t = gtk_editable_get_text(entry);
        int p = rdx_clamp_pos(t ? t : "", pos);
        gtk_entry_grab_focus_without_selecting(entry);
        gtk_editable_set_position(entry, p);
        gtk_editable_select_region(entry, p, p);
        g_conv_last_row = row;
        g_conv_last_caret = p;
        g_conv_last_sel_s = p;
        g_conv_last_sel_e = p;
        if (rdx_trace_enabled()) {
            fprintf(stderr, "DBG-CONV-CARET row=%d pos=%d text=%s\n", row, p, t ? t : "");
        }
    }
    g_conv_caret_row = -1;
    g_conv_caret_pos = -1;
    return 0;
}

void blood_radix_request_conv_caret(int32_t row, int64_t pos, uint64_t nonce) {
    (void)nonce;
    g_conv_caret_row = (row == 1) ? 1 : 0;
    g_conv_caret_pos = (int32_t)pos;
    if (!g_conv_caret_scheduled) {
        g_conv_caret_scheduled = 1;
        g_timeout_add(30u, rdx_apply_conv_caret_cb, NULL);
    }
}

// ---- Caret restore after undo/redo/history recall ----
static int rdx_apply_caret_cb(void *data) {
    (void)data;
    if (g_caret_pos < 0) return 0;
    void *main_btn = NULL;
    void *mode_btn = NULL;
    void *root = rdx_find_root(&main_btn, &mode_btn);
    void *entry = root ? rdx_find_class(root, "entry-text") : NULL;
    if (entry) {
        const char *t = gtk_editable_get_text(entry);
        int p = rdx_clamp_pos(t ? t : "", (int)g_caret_pos);
        gtk_entry_grab_focus_without_selecting(entry);
        gtk_editable_set_position(entry, p);
        gtk_editable_select_region(entry, p, p);
        if (rdx_trace_enabled()) {
            fprintf(stderr, "DBG-CARET pos=%d text=%s\n", p, t ? t : "");
        }
    }
    g_caret_pos = -1;
    return 0;
}

void blood_radix_request_caret(int64_t pos, uint64_t nonce) {
    (void)nonce;
    g_caret_pos = pos;
    g_timeout_add(30u, rdx_apply_caret_cb, NULL);
}

// ---- History auto-scroll to the newest row after a deferred reconcile ----
static int32_t g_rdx_hist_rows = -1;
static int32_t g_rdx_hist_pending = 0;

static int rdx_hist_scroll_cb(void *data) {
    (void)data;
    g_rdx_hist_pending = 0;
    void *main_btn = NULL;
    void *mode_btn = NULL;
    void *root = rdx_find_root(&main_btn, &mode_btn);
    if (!root) return 0;
    void *list = rdx_find_class(root, "history-list");
    if (!list) {
        g_rdx_hist_rows = -1;
        return 0;
    }
    int maxchars = gtk_widget_get_width(root) > 0 && gtk_widget_get_width(root) <= 400 ? 6 : 12;
    rdx_history_ellipsize_rec(list, maxchars);
    int32_t n = 0;
    void *child = gtk_widget_get_first_child(list);
    while (child) {
        n++;
        child = gtk_widget_get_next_sibling(child);
    }
    int32_t first = g_rdx_hist_rows < 0;
    if (first || n > g_rdx_hist_rows) {
        void *sw = rdx_find_class(root, "history-scroll");
        void *adj = sw ? gtk_scrolled_window_get_vadjustment(sw) : NULL;
        if (adj) gtk_adjustment_set_value(adj, gtk_adjustment_get_upper(adj));
    }
    g_rdx_hist_rows = n;
    return 0;
}

static void rdx_history_autoscroll(void *root) {
    (void)root;
    if (g_rdx_hist_pending) return;
    g_rdx_hist_pending = 1;
    g_timeout_add(60u, rdx_hist_scroll_cb, NULL);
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
extern void adw_preferences_row_set_use_markup(void *self, int use_markup);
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
    int32_t want_favorites;
    char labels[40][192];
    int32_t vals[12];
} RdxPrefs;

typedef struct {
    char code[8];
    char name[96];
    char symbol[24];
    int32_t fav;
} RdxCurr;

static RdxPrefs *g_rdx_prefs = NULL;
static RdxCurr g_rdx_currs[256];
static int32_t g_rdx_ncurrs = 0;
static char g_rdx_pref_fav_codes[256][8];
static int32_t g_rdx_pref_nfavs = 0;
static void *g_rdx_fav_rows[256];
static void *g_rdx_fav_switches[256];
static char g_rdx_fav_hay[256][224];
static int32_t g_rdx_nfav_rows = 0;
static int32_t g_rdx_fav_syncing = 0;
static int32_t g_rdx_fav_pushed = 0;

static int rdx_in_fav_codes(const char *code) {
    for (int32_t i = 0; i < g_rdx_pref_nfavs; i++) {
        if (strcmp(g_rdx_pref_fav_codes[i], code) == 0) return 1;
    }
    return 0;
}

static void rdx_parse_prefs(const char *data, RdxPrefs *p, int want_labels) {
    if (!data) data = "";
    if (want_labels) p->want_favorites = 0;
    int label_count = 0;
    g_rdx_ncurrs = 0;
    g_rdx_pref_nfavs = 0;
    size_t total = strlen(data);
    size_t start = 0u;
    while (start <= total) {
        size_t end = start;
        while (end < total && data[end] != '\n') end++;
        if (end > start) {
            const char *line = data + start;
            size_t len = end - start;
            char tag[4];
            rdx_copy_field(line, len, 0, tag, sizeof tag);
            if (strcmp(tag, "V") == 0) {
                for (int i = 0; i < 11; i++) p->vals[i] = rdx_to_int_field(line, len, i + 1);
            } else if (strcmp(tag, "W") == 0) {
                p->want_favorites = rdx_to_int_field(line, len, 1);
            } else if (strcmp(tag, "L") == 0) {
                if (want_labels && label_count < 40) {
                    rdx_copy_field(line, len, 1, p->labels[label_count++], sizeof(p->labels[0]));
                }
            } else if (strcmp(tag, "F") == 0) {
                if (g_rdx_pref_nfavs < 256) {
                    rdx_copy_field(line, len, 1, g_rdx_pref_fav_codes[g_rdx_pref_nfavs++], 8u);
                }
            } else if (strcmp(tag, "C") == 0) {
                if (g_rdx_ncurrs < 256) {
                    RdxCurr *c = &g_rdx_currs[g_rdx_ncurrs++];
                    rdx_copy_field(line, len, 1, c->code, sizeof c->code);
                    rdx_copy_field(line, len, 2, c->name, sizeof c->name);
                    rdx_copy_field(line, len, 3, c->symbol, sizeof c->symbol);
                    c->fav = rdx_in_fav_codes(c->code);
                }
            }
        }
        if (end >= total) break;
        start = end + 1u;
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

static void on_fav_switch(void *sw, void *pspec, void *data) {
    (void)pspec;
    if (g_rdx_fav_syncing) return;
    int idx = (int)(uintptr_t)data;
    if (idx < 1 || idx > g_rdx_ncurrs) return;
    RdxCurr *c = &g_rdx_currs[idx - 1];
    int active = gtk_switch_get_active(sw) ? 1 : 0;
    c->fav = active;
    snprintf(g_rdx_fav_pending, sizeof g_rdx_fav_pending, "%s\t%d", c->code, active);
    g_rdx_fav_pending_set = 1;
    rdx_prefs_activate("fav-toggle");
}

static void on_fav_search_changed(void *search, void *data) {
    (void)data;
    const char *q = gtk_editable_get_text(search);
    for (int32_t i = 0; i < g_rdx_nfav_rows; i++) {
        if (!g_rdx_fav_rows[i]) continue;
        int vis = (!q || !*q || rdx_contains_ci(g_rdx_fav_hay[i], q)) ? 1 : 0;
        gtk_widget_set_visible(g_rdx_fav_rows[i], vis);
    }
}

static void rdx_open_favorites(RdxPrefs *p) {
    if (!p || !p->dialog) return;
    const char *title = p->labels[15][0] ? p->labels[15] : "Favorite Currencies";
    const char *search_ph = p->labels[31][0] ? p->labels[31] : "Search currencies";
    void *content = gtk_box_new(1, 0);
    void *header = adw_header_bar_new();
    void *title_lbl = gtk_label_new(title);
    adw_header_bar_set_title_widget(header, title_lbl);
    gtk_box_append(content, header);
    void *search = gtk_search_entry_new();
    gtk_search_entry_set_placeholder_text(search, search_ph);
    gtk_widget_set_margin_top(search, 12);
    gtk_widget_set_margin_bottom(search, 6);
    gtk_widget_set_margin_start(search, 12);
    gtk_widget_set_margin_end(search, 12);
    g_signal_connect_data(search, "search-changed", (BloodGCallback)on_fav_search_changed, NULL, NULL, 0);
    gtk_box_append(content, search);
    void *list = gtk_list_box_new();
    gtk_widget_add_css_class(list, "boxed-list");
    gtk_widget_set_margin_top(list, 6);
    gtk_widget_set_margin_bottom(list, 12);
    gtk_widget_set_margin_start(list, 12);
    gtk_widget_set_margin_end(list, 12);
    gtk_widget_set_valign(list, 1);
    gtk_list_box_set_selection_mode(list, 0);
    g_rdx_fav_rows[0] = NULL;
    g_rdx_nfav_rows = 0;
    for (int32_t i = 0; i < g_rdx_ncurrs && i < 256; i++) {
        RdxCurr *c = &g_rdx_currs[i];
        void *row = adw_action_row_new();
        adw_preferences_row_set_use_markup(row, 0);
        adw_preferences_row_set_title(row, c->name);
        adw_action_row_set_subtitle(row, c->code);
        void *sw = gtk_switch_new();
        gtk_widget_set_valign(sw, 2);
        gtk_switch_set_active(sw, c->fav ? 1 : 0);
        g_object_set_data(sw, "rdx-fav-idx", (void *)(uintptr_t)(i + 1));
        g_signal_connect_data(sw, "notify::active", (BloodGCallback)on_fav_switch,
                              (void *)(uintptr_t)(i + 1), NULL, 0);
        gtk_widget_set_visible(sw, 1);
        adw_action_row_add_suffix(row, sw);
        gtk_widget_set_visible(row, 1);
        gtk_list_box_append(list, row);
        g_rdx_fav_rows[i] = row;
        g_rdx_fav_switches[i] = sw;
        char nl[128];
        rdx_lower_copy(c->name, nl, sizeof nl);
        snprintf(g_rdx_fav_hay[i], sizeof g_rdx_fav_hay[i], "%s %s", nl, c->code);
        g_rdx_nfav_rows++;
    }
    void *scroll = gtk_scrolled_window_new();
    gtk_scrolled_window_set_policy(scroll, 2, 1);
    gtk_widget_set_vexpand(scroll, 1);
    gtk_scrolled_window_set_child(scroll, list);
    gtk_box_append(content, scroll);
    void *page = adw_navigation_page_new(content, title);
    adw_preferences_dialog_push_subpage(p->dialog, page);
    g_rdx_fav_pushed = 1;
}

static void on_pref_favorites(void *row, void *data) {
    (void)row;
    (void)data;
    if (!g_rdx_prefs || g_rdx_prefs->syncing) return;
    rdx_open_favorites(g_rdx_prefs);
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
    g_rdx_fav_syncing = 1;
    for (int32_t i = 0; i < g_rdx_nfav_rows && i < g_rdx_ncurrs; i++) {
        if (g_rdx_fav_switches[i]) {
            gtk_switch_set_active(g_rdx_fav_switches[i], g_rdx_currs[i].fav ? 1 : 0);
        }
    }
    g_rdx_fav_syncing = 0;
    if (p->want_favorites && !g_rdx_fav_pushed) {
        rdx_open_favorites(p);
    }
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
    // The sheet clamps to the window's content width automatically; the
    // AdwBottomSheet minimum-width warning is filtered in rdx_log_writer.
    RdxPrefs *p = (RdxPrefs *)calloc(1u, sizeof(RdxPrefs));
    if (!p) return;
    rdx_parse_prefs(data, p, 1);
    g_rdx_fav_pushed = 0;
    g_rdx_nfav_rows = 0;
    void *dlg = adw_preferences_dialog_new();
    g_object_ref_sink(dlg);
    adw_dialog_set_title(dlg, p->labels[0][0] ? p->labels[0] : "Preferences");
    adw_dialog_set_content_width(dlg, 350);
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
    {
        void *pct_lbl = gtk_label_new("%");
        gtk_widget_set_visible(pct_lbl, 1);
        adw_action_row_add_suffix(spin_bitpct, pct_lbl);
    }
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

    adw_dialog_set_content_width(dlg, 350);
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
    g_rdx_fav_pushed = 0;
    g_rdx_nfav_rows = 0;
    if (g_rdx_prefs) {
        free(g_rdx_prefs);
        g_rdx_prefs = NULL;
    }
}
