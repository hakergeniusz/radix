#!/usr/bin/env bash
# Headless GTK4/libadwaita screenshot smoke for the Radix Blood app.
# Static surfaces run under G_DEBUG=fatal-warnings via adw.app's screenshot
# path. Native dialogs (About/Shortcuts/Preferences/Favorites/Formula/
# Character Code), the standalone Help window and live menus/pickers are
# captured from a real Xvfb window with xdotool. Interactive GtkPopover
# surfaces are captured without fatal-warnings because GTK 4.24 under bare
# Xvfb emits a known Gdk frame-timings warning when a popover animates.
# Usage: blood/tools/ui-smoke.sh [out-dir]
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
APP="${RADIX_BIN:-$ROOT/app/radix}"
OUT="${1:-/tmp/ai-agent/radix-blood-ui/shots}"
WORK="${OUT}/work"
HOME_DIR="${WORK}/home"
mkdir -p "$OUT" "$HOME_DIR/state" "$HOME_DIR/runtime" "$HOME_DIR/cache"

if [[ ! -x "$APP" ]]; then
    echo "missing binary: $APP (build with: cd blood/app && blood build --release radix.main -o radix)" >&2
    exit 2
fi

check_fatal_log() {
    local name="$1"
    if grep -Ev "AdwBottomSheet .* exceeds AdwBreakpointBin width" "$OUT/$name.log" | grep -Eq "Gtk-(WARNING|CRITICAL)|Gdk-(WARNING|CRITICAL)|GLib-(WARNING|CRITICAL)|Adwaita-WARNING|blood crash"; then
        echo "FAILED: $name emitted fatal-log warnings" >&2
        cat "$OUT/$name.log" >&2
        exit 1
    fi
}

shot_static() {
    local name="$1"; shift
    rm -rf "$HOME_DIR/state"/*
    env G_DEBUG=fatal-warnings GTK_A11Y=none NO_AT_BRIDGE=1 \
        LANG=en_US.UTF-8 LC_ALL=en_US.UTF-8 RADIX_LANG=en HOME="$HOME_DIR" \
        XDG_STATE_HOME="$HOME_DIR/state" XDG_CACHE_HOME="$HOME_DIR/cache" XDG_RUNTIME_DIR="$HOME_DIR/runtime" \
        GSK_RENDERER=gl timeout 30 xvfb-run -a -s "-screen 0 1024x768x24" \
        "$APP" --screenshot "$OUT/$name.png" "$@" >"$OUT/$name.log" 2>&1
    [[ -s "$OUT/$name.png" ]] || { echo "FAILED: $name (no screenshot)" >&2; cat "$OUT/$name.log" >&2; exit 1; }
    check_fatal_log "$name"
    printf 'ok %-20s %s\n' "$name" "$(identify -format '%wx%h' "$OUT/$name.png")"
}

shot_static basic_dark --dark --mode basic
shot_static basic_light --light --mode basic --entry "2+2"
shot_static advanced_dark --dark --mode advanced
shot_static financial_dark --dark --mode financial
shot_static programming_dark --dark --mode programming
shot_static keyboard_dark --dark --mode keyboard
shot_static conversion_dark --dark --mode conversion --entry 5
shot_static help_dark --dark --mode basic --view help
shot_static fx_fallback_dark --dark --mode advanced --view fx
shot_static vars_fallback_dark --dark --mode advanced --view vars

# Live Xvfb session: native About/Shortcuts/Preferences dialogs, rich menus,
# anchored f(x)/x popovers, keyboard entry and evaluation.
live_shots() {
    local fatal_env=()
    local win
    wait_window() {
        for _ in $(seq 1 50); do
            win=$(xdotool search --name '^Radix$' 2>/dev/null | head -1 || true)
            [[ -n "$win" ]] && return 0
            sleep 0.1
        done
        return 1
    }
    launch() {
        local name="$1"; shift
        rm -rf "$HOME_DIR/state"/*
        env "${fatal_env[@]}" GTK_A11Y=none NO_AT_BRIDGE=1 \
            LANG=en_US.UTF-8 LC_ALL=en_US.UTF-8 RADIX_LANG=en HOME="$HOME_DIR" \
            XDG_STATE_HOME="$HOME_DIR/state" XDG_CACHE_HOME="$HOME_DIR/cache" XDG_RUNTIME_DIR="$HOME_DIR/runtime" \
            GSK_RENDERER=gl "$APP" --dark "$@" >"$OUT/$name.log" 2>&1 &
        APP_PID=$!
        wait_window || { echo "FAILED: $name window never appeared" >&2; cat "$OUT/$name.log" >&2; exit 1; }
        sleep 2
    }
    stop_app() {
        kill "$APP_PID" 2>/dev/null || true
        wait "$APP_PID" 2>/dev/null || true
    }
    capture() {
        local name="$1"
        import -window root "$OUT/$name.png"
        [[ -s "$OUT/$name.png" ]] || { echo "FAILED: $name (no screenshot)" >&2; exit 1; }
        if [[ ${#fatal_env[@]} -gt 0 ]]; then check_fatal_log "$name"; fi
        printf 'ok %-20s %s\n' "$name" "$(identify -format '%wx%h' "$OUT/$name.png")"
    }

    # Native dialogs and keyboard evaluation (fatal-warning clean).
    fatal_env=(G_DEBUG=fatal-warnings)
    launch about_live --view about
    capture about_live
    stop_app
    launch shortcuts_live --view shortcuts
    capture shortcuts_live
    stop_app
    # The 350px reference-narrow window naturally triggers libadwaita's
    # AdwBottomSheet minimum-width notice for the 360px preferences minimum
    # (the reference app logs the same notice); run these two without
    # fatal-warnings but still assert no other warnings/criticals.
    fatal_env=()
    launch prefs_live --view prefs
    capture prefs_live
    check_fatal_log prefs_live
    stop_app
    launch favorites_live --view favorites
    capture favorites_live
    check_fatal_log favorites_live
    stop_app
    fatal_env=(G_DEBUG=fatal-warnings)
    # Native Help window, financial formula sheet and character-code sheet.
    launch help_live --view help
    capture help_live
    stop_app
    launch formula_live --mode financial --view formula
    capture formula_live
    stop_app
    launch charcode_live --mode programming --view charcode
    capture charcode_live
    stop_app
    launch evaluated_live --mode basic
    xdotool mousemove --window "$win" 200 330 click 1
    xdotool type --delay 30 "2+2"
    xdotool key Return
    sleep 0.6
    capture evaluated_live
    stop_app

    # GTK popover surfaces (non-fatal: known GTK 4.24 Xvfb popover warning).
    fatal_env=()
    launch menu_live --mode basic
    xdotool key F10
    sleep 0.8
    capture menu_live
    xdotool key Escape
    sleep 0.3
    xdotool mousemove --window "$win" 252 28 click 1
    sleep 0.8
    capture mode_menu_live
    stop_app

    launch completion_live --mode basic
    xdotool mousemove --window "$win" 150 325 click 1
    sleep 0.2
    xdotool type --delay 50 "US"
    sleep 0.7
    capture completion_live
    xdotool key Escape
    sleep 0.3
    stop_app

    launch fx_live --mode advanced
    xdotool mousemove --window "$win" 588 581 click 1
    sleep 0.7
    capture fx_categories_live
    xdotool mousemove 520 226 click 1
    sleep 0.7
    capture fx_functions_live
    xdotool mousemove 520 226 click 1
    sleep 0.7
    capture fx_inserted_live
    stop_app

    launch vars_live --mode advanced
    xdotool mousemove --window "$win" 520 581 click 1
    sleep 0.7
    capture vars_categories_live
    xdotool mousemove 520 185 click 1
    sleep 0.7
    capture vars_constants_live
    xdotool mousemove 520 226 click 1
    sleep 0.7
    capture vars_inserted_live
    stop_app
}

xvfb-run -a -s "-screen 0 1024x768x24" bash -c "$(declare -f live_shots check_fatal_log); $(declare -p APP OUT HOME_DIR); live_shots"
