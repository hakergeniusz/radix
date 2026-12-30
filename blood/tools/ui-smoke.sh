#!/usr/bin/env bash
# Headless GTK4/libadwaita screenshot smoke for the Radix Blood app.
# Runs under Xvfb with fatal GLib warnings and checks that every surface
# produces a non-empty PNG. Usage: blood/tools/ui-smoke.sh [out-dir]
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
APP="${RADIX_BIN:-$ROOT/app/radix}"
OUT="${1:-/tmp/ai-agent/radix-blood-ui/shots}"
WORK="${OUT}/work"
mkdir -p "$OUT" "$WORK/state" "$WORK/runtime"

if [[ ! -x "$APP" ]]; then
    echo "missing binary: $APP (build with: cd blood/app && blood build --release radix.main -o radix)" >&2
    exit 2
fi

shot() {
    local name="$1"; shift
    rm -rf "$WORK/state"/*
    env G_DEBUG=fatal-warnings GTK_A11Y=none NO_AT_BRIDGE=1 RADIX_LANG=en \
        XDG_STATE_HOME="$WORK/state" XDG_RUNTIME_DIR="$WORK/runtime" \
        GSK_RENDERER=gl timeout 30 xvfb-run -a -s "-screen 0 1280x800x24" \
        "$APP" --screenshot "$OUT/$name.png" "$@" >"$OUT/$name.log" 2>&1
    if [[ ! -s "$OUT/$name.png" ]]; then
        echo "FAILED: $name (no screenshot)" >&2
        cat "$OUT/$name.log" >&2
        exit 1
    fi
    local size
    size="$(identify -format '%wx%h' "$OUT/$name.png" 2>/dev/null || echo 'png')"
    printf 'ok %-18s %s\n' "$name" "$size"
}

shot basic_dark --dark --mode basic
shot basic_light --light --mode basic --entry "2+2"
shot advanced_dark --dark --mode advanced
shot financial_dark --dark --mode financial
shot programming_dark --dark --mode programming
shot keyboard_dark --dark --mode keyboard
shot conversion_dark --dark --mode conversion --entry 5
shot prefs_dark --dark --mode basic --view prefs
shot favorites_dark --dark --mode basic --view favorites --entry ""
shot about_dark --dark --mode basic --view about
shot shortcuts_dark --dark --mode basic --view shortcuts
shot help_dark --dark --mode basic --view help
shot fx_dark --dark --mode advanced --view fx
shot vars_dark --dark --mode advanced --view vars
