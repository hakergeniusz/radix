# Radix in Blood (beta)

Native Blood rewrite of the Radix calculator UI, built with `blood-gtk` v0.4.0.
The original Rust application and documentation remain the behavioural
reference; this directory is the Blood implementation.

## Build and test

```sh
cd blood/app
blood check
blood test --release
blood build --release radix.main -o radix
```

Headless GTK/Xvfb screenshot smoke (23 surfaces; static shots, native dialogs
and evaluation run under `G_DEBUG=fatal-warnings`):

```sh
blood/tools/ui-smoke.sh /tmp/ai-agent/radix-blood-ui/shots
```

Requires Blood 0.0.26 and the GTK4/libadwaita development packages used by
`blood-gtk` (plus GMP/MPFR for the numeric engine), plus `xvfb-run`, `xdotool`
and ImageMagick `import`/`identify` for the live overlay smoke shots.

## Current status

- Six modes — Basic, Advanced, Financial, Programming, Keyboard, Conversion —
  with per-mode window widths (360/700) applied live on mode switches, header
  mode menu and primary menu (New Window, Clear History, four result formats,
  Preferences, Keyboard Shortcuts, Help, About Calculator).
- Native GMenu popovers: mode menu and primary menu use radio indicators for
  Mode, Result Format and Theme, bold section headers ("Result Format",
  "Theme"), right-aligned accelerators, and `:close`-only window decorations.
  F10 opens the primary menu; mode accelerators Ctrl+Alt+B/A/F/P/C/K work.
- Header has undo/redo icon buttons with entry undo/redo stacks (Ctrl+Z /
  Ctrl+Shift+Z); the display entry is now a real editable `GtkEntry` (caret,
  typing, Return to evaluate, Escape to clear), and after `=` the result stays
  in the entry as in the reference (digits start a fresh entry, operators
  continue).
- Basic and wide display cards match the reference layout: full-bleed Basic
  card, inset rounded wide cards, bottom-anchored history rows with separate
  echo/equals/result columns, entry strip with backspace icon (hidden in
  Keyboard mode).
- Keypads follow the measured reference geometry: 44px buttons (53px in
  Programming), 4px gaps, 64px columns, 109px Financial formula buttons,
  221px Currency Conversion, 36px Programming hex digits, 130px
  base/word-size buttons, and a double-height `=` spanning the last two rows
  in every calc mode.
- **Preferences** is a native nested `AdwPreferencesDialog` with live General
  and Currency Conversion groups (spin/switch/combo/action rows, bit-flip
  frequency sensitivity) wired through hidden actions back into Blood state
  and persistence. **Favorite Currencies** opens the searchable in-window page
  with per-currency switches and returns to Preferences.
- **About Calculator** is a native `AdwAboutDialog` (icon, name, developer,
  version `51.0.0-rc.7`, Website, Report an Issue, Credits, Legal). **Keyboard
  Shortcuts** is a native `AdwShortcutsDialog` with search, section pills and
  keycap rendering for all five reference sections.
- **f(x)** and **x** keypad buttons open anchored `GtkPopover`s with category
  rows (chevrons), drill-down lists with "‹ Category" back rows, a search
  entry below the list, and insert into the entry through hidden actions.
- Help view with search filtering, fallback in-window picker pages, and the
  Conversion pane (category/from/to selectors, live result preview from
  bundled rates, conversion keypad) remain wired for tests/CLI inspection.
- Financial formula dialogs (Ctrm, Ddb, Fv, Gpm, Pmt, Pv, Rate, Sln, Syd, Term)
  and Insert Character Code remain in-window form views with validation.
- Color scheme follows `--dark`/`--light`, persisted `color_scheme`, or the
  system scheme; UI language follows `RADIX_LANG`/`LANGUAGE`/`LC_ALL`/
  `LC_MESSAGES`/`LANG`.
- 11/11 Blood tests pass (`blood test --release`), including a headless
  `adw.app.TestBackend` UI test and native data helpers.
- CLI flags for smoke/debug: `--screenshot PATH`, `--mode basic|advanced|
  financial|programming|keyboard|conversion`, `--view prefs|favorites|about|
  shortcuts|help|fx|vars`, `--entry TEXT`, `--dark`, `--light`, `--width`,
  `--height`, `--version`.

## Remaining gaps

- Live exchange-rate fetching and entry auto-completion remain unimplemented
  (bundled snapshot is used); Currency Conversion prefs rows persist state
  but completion behavior is pending.
- `New Window` (Ctrl+N) is still a toast placeholder; factorization (`a×b` /
  Ctrl+F) and clipboard copy/paste shortcuts are not wired.
- Favorite Currencies is an in-window page rather than an `AdwPreferencesDialog`
  navigation subpage (reference pushes a native subpage over Preferences);
  the arrow/row activation works and Back reopens native Preferences.
- f(x)/x popovers omit the "Defined" category/custom-function builder and
  show plain-label search results without descriptions; Help is still an
  in-window searchable list, not a full GNOME help window.
- While native Preferences is open on a narrow window, the backdrop window
  temporarily widens from 360 to 370 (outer width) so libadwaita 1.10's
  360px minimum preferences sheet fits without an Adwaita width warning.
- GTK 4.24 under bare Xvfb emits `gdk_frame_timings_submitted()` warnings when
  GtkPopover menus/pickers animate; the smoke script runs those shots without
  `G_DEBUG=fatal-warnings` and keeps static surfaces, native dialogs and
  evaluation fatal-warning clean.
- Entry undo/redo tracks whole-entry snapshots; selection-aware editing and
  the reference's operator-symbol keyboard remaps (`*`→× etc.) are partial.
- Math-fix / random-bit-flip / live currency logic outside these UI surfaces
  remains the responsibility of the parallel logic track.
