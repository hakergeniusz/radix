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

Headless GTK/Xvfb screenshot smoke (fatal GLib warnings, all surfaces):

```sh
blood/tools/ui-smoke.sh /tmp/ai-agent/radix-blood-ui/shots
```

Requires Blood 0.0.26 and the GTK4/libadwaita development packages used by
`blood-gtk` (plus GMP/MPFR for the numeric engine).

## Current status

- Six modes — Basic, Advanced, Financial, Programming, Keyboard, Conversion —
  with per-mode default window widths (360/700), header mode menu and
  primary menu (New Window, Clear History, four result formats, Preferences,
  Keyboard Shortcuts, Help, About Calculator).
- Header chrome follows the reference: centered localized mode title, mode
  dropdown menu, hamburger menu, and `:close`-only decoration layout. The
  main menu's `New Window` item is a toast placeholder in this beta.
- Basic and wide display cards match the reference layout: full-bleed Basic
  card, inset rounded wide cards, bottom-anchored history rows with separate
  echo/equals/result columns, entry strip with backspace icon (hidden in
  Keyboard mode).
- Keypads follow the measured reference geometry: 44px buttons (53px in
  Programming), 4px gaps, 64px columns, 109px Financial formula buttons,
  221px Currency Conversion, 36px Programming hex digits, 130px
  base/word-size buttons, and a double-height `=` spanning the last two rows
  in every calc mode.
- Preferences view mirrors the reference groups: General (Number of
  Decimals, Trailing Zeroes, Group Digits, Angle Units in Radians/Degrees/
  Gradians order, Word Size, 2026 math fixes, random bit flips + frequency)
  and Currency Conversion (refresh interval, display, auto-completion list,
  Favorite Currencies subpage with search and per-currency switches).
- About Calculator view (icon, name, version `51.0.0-rc.7`, developer,
  Website/Report an Issue, Credits/Legal/copyright) and Keyboard Shortcuts
  view (General, Switching Modes, Programming Mode, Keyboard Entry,
  Equation) are wired.
- Help view with search filtering, f(x) and variables/constants in-window
  picker views, and the Conversion pane (category/from/to selectors, live
  result preview from bundled rates, conversion keypad) are wired.
- **Financial formula dialogs** (Ctrm, Ddb, Fv, Gpm, Pmt, Pv, Rate, Sln, Syd,
  Term) and **Insert Character Code** remain in-window form views with
  validation and the existing vectors.
- Color scheme follows `--dark`/`--light` for screenshots, persisted
  `color_scheme`, or the system scheme; UI language follows
  `RADIX_LANG`/`LANGUAGE`/`LC_ALL`/`LC_MESSAGES`/`LANG`.
- 10/10 Blood tests pass (`blood test --release`), including a headless
  `adw.app.TestBackend` UI test covering the main shell, all modes, prefs,
  favorites, about, shortcuts, help, and picker views.
- CLI flags for smoke/debug: `--screenshot PATH`, `--mode basic|advanced|
  financial|programming|keyboard|conversion`, `--view prefs|favorites|about|
  shortcuts|help|fx|vars`, `--entry TEXT`, `--dark`, `--light`, `--width`,
  `--height`, `--version`.

## Remaining gaps

- Live exchange-rate fetching and entry auto-completion remain unimplemented
  (bundled snapshot is used); Currency Conversion prefs rows persist state
  but currently affect only future completion behavior.
- Main menu is a `GtkMenuButton` without radio indicators or section header
  text for Result Format; the reference uses `GMenu` radio sections and an
  accelerator column.
- Preferences/About/Shortcuts are in-window `AdwToolbarView` pages instead
  of nested `AdwPreferencesDialog` / `AdwAboutDialog` / `AdwShortcutsDialog`
  sheets; the Shortcuts view has no search field/section pills.
- f(x)/x pickers are in-window views with flat buttons instead of anchored
  popovers with category drill-down and custom-function builder; factorization
  (`a×b` / Ctrl+F) still shows a beta toast.
- Undo/redo header buttons and keyboard editing inside the display entry are
  not implemented (keypad token insertion and EntryRow forms work).
- Dynamic per-mode window width changes on live mode switches are only
  applied at launch; no width animation.
- Reference math-fix / random-bit-flip / app-state behavior outside these UI
  surfaces remains the responsibility of the parallel logic track.
