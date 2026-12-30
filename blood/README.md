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

Headless GTK/Xvfb screenshot smoke (24 surfaces; static shots, native dialogs
and evaluation run under `G_DEBUG=fatal-warnings`):

```sh
blood/tools/ui-smoke.sh /tmp/ai-agent/radix-blood-ui/shots
```

Requires Blood 0.0.26 and the GTK4/libadwaita development packages used by
`blood-gtk` (plus GMP/MPFR for the numeric engine and libcurl for live
exchange rates), plus `xvfb-run`, `xdotool` and ImageMagick
`import`/`identify` for the live overlay smoke shots.

## Current status

- Six modes — Basic, Advanced, Financial, Programming, Keyboard, Conversion —
  with per-mode window widths (360/700) applied live on mode switches, header
  mode menu and primary menu (New Window, Clear History, four result formats,
  Preferences, Keyboard Shortcuts, Help, About Calculator).
- Native GMenu popovers: mode menu and primary menu use radio indicators for
  Mode, Result Format and Theme, bold section headers ("Result Format",
  "Theme"), right-aligned accelerators, and `:close`-only window decorations.
  F10 opens the primary menu; mode accelerators Ctrl+Alt+B/A/F/P/K/C and the
  Ctrl+Alt+T Keyboard alias work.
- Header has undo/redo icon buttons with entry undo/redo stacks (Ctrl+Z /
  Ctrl+Shift+Z); the display entry is now a real editable `GtkEntry` (caret,
  typing, Return/= to evaluate, Escape to dismiss completion / clear selection
  / clear entry), and after `=` the result stays in the entry as in the
  reference (digits start a fresh entry, operators continue).
- Keyboard entry remaps: `*`→×, `/`→÷, `**`→^, Ctrl+2 (x²), Ctrl+R (√),
  Ctrl+I (x⁻¹), Ctrl+P (π), Ctrl+T (τ), Ctrl+' (°), Ctrl+E (×10^),
  Alt+[ / Ctrl+[ (floor/ceiling pairs), Alt+0–9 / Ctrl+0–9 subscript and
  superscript digits, Ctrl+− superscript minus. Return and `=` keep focus in
  the entry; native Ctrl+C/Ctrl+V/Ctrl+A/Ctrl+X clipboard editing works.
- Currency-code auto-completion popover anchors above the entry with matching
  codes and detail lines (name - symbol, or symbol under Currency Code),
  honors All/Favorites, replaces the trailing token on Tab/click, and closes
  on Escape without touching the typed text.
- Factorization (Ctrl+F and the a×b keypad button) replaces the entry with the
  prime product (360 → 2×2×2×3×3×5) with localized errors for non-integers and
  values above u64.
- **New Window** (Ctrl+N/menu) opens an independent window instance; Ctrl+W
  closes the current window and Ctrl+Q quits.
- Live exchange rates are fetched in a background libcurl thread (8 s timeout,
  no GMainLoop/VFS warning under Xvfb) from open.er-api.com, parsed from JSON,
  cached verbatim under `XDG_CACHE_HOME/io.github.hakergeniusz.Radix/rates.json`,
  and used for conversion with bundled offline fallback. Refresh interval
  Preferences trigger a fetch when stale; the Currency ⓘ button opens a native
  Exchange Rate Details dialog with per-unit cards, update date, source label
  and Refresh Rates action.
- **Preferences** is a native nested `AdwPreferencesDialog` with live General
  and Currency Conversion groups (spin/switch/combo/action rows, bit-flip
  frequency sensitivity) wired through hidden actions back into Blood state
  and persistence. **Favorite Currencies** is a native
  `AdwPreferencesDialog` navigation subpage pushed over Preferences with a
  back header, always-visible search entry, two-line rows sorted by name and a
  switch per currency; toggles persist and drive the completion filter.
- **About Calculator** is a native `AdwAboutDialog` (icon, name, developer,
  version `51.0.0-rc.7`, Website, Report an Issue, Credits, Legal). **Keyboard
  Shortcuts** is a native `AdwShortcutsDialog` with search, section pills and
  keycap rendering for all five reference sections.
- **f(x)** and **x** native anchored `GtkPopover`s now cover the full reference
  picker surface: category rows with chevrons, a **Defined** category for user
  functions, template rows (`sin(x)`, `sin⁻¹(x)`, …), search below the list
  filtering names (including inverse lookups such as `asin`), and the custom
  function builder (name, argument stepper, ⊕ inserts `name(x; y) = `). The x
  popover has `_ = <last result>`, `rand`, user variables with delete buttons,
  the full 20-constant five-category catalog with typed names, and the
  variable assignment row (`name=`); picker data refreshes live as variables
  and functions change. Functions define and call through the evaluator.
- Basic and wide display cards match the reference layout: full-bleed Basic
  card, inset rounded wide cards, bottom-anchored history rows with separate
  echo/equals/result columns, entry strip with backspace icon (hidden in
  Keyboard mode).
- Keypads follow the measured reference geometry: 44px buttons (53px in
  Programming), 4px gaps, 64px columns, 109px Financial formula buttons,
  221px Currency Conversion, 36px Programming hex digits, 130px
  base/word-size buttons, and a double-height `=` spanning the last two rows
  in every calc mode. Programming base/word buttons reflect live state;
  Ctrl+B/O/D/H switch bases.
- Conversion mode lands on the reference fresh default Angle with Degrees
  (Decimal) → Radians, with a live editable source value entry and the
  conversion keypad; conversion source typing updates the target live.
- Help view with search filtering, fallback in-window picker pages, and the
  Conversion pane (category/from/to selectors, live result preview from
  live/cached/bundled rates, conversion keypad) remain wired for tests/CLI
  inspection.
- Financial formula dialogs (Ctrm, Ddb, Fv, Gpm, Pmt, Pv, Rate, Sln, Syd, Term)
  and Insert Character Code remain in-window form views with validation.
- Color scheme follows `--dark`/`--light`, persisted `color_scheme`, or the
  system scheme; UI language follows `RADIX_LANG`/`LANGUAGE`/`LC_ALL`/
  `LC_MESSAGES`/`LANG`.
- 16/16 Blood tests pass (`blood test --release`), including headless
  `adw.app.TestBackend` UI tests, rates parsing/cache helpers, picker catalog
  and currency autocompletion tests, factorization vectors, and user-function
  definition/call vectors.
- CLI flags for smoke/debug: `--screenshot PATH`, `--mode basic|advanced|
  financial|programming|keyboard|conversion`, `--view prefs|favorites|about|
  shortcuts|help|fx|vars`, `--entry TEXT`, `--dark`, `--light`, `--width`,
  `--height`, `--version`.

## Remaining gaps

- Help is still an in-window searchable list rather than a full GNOME help
  window. Financial formula and character-code dialogs remain in-window form
  views rather than native `AdwDialog` sheets.
- The Conversion pane still uses stacked AdwComboRow selectors instead of the
  reference's flat category dropdown plus per-row unit popovers; only the
  source row is editable (the target row is read-only), swap/role semantics
  are simplified, and DMS `°′″` input/parsing/rendering and unit-search
  popovers are not implemented.
- History rows are display-only (not clickable to restore an equation), and
  Alt+←/→ history cycling is not wired.
- While native Preferences is open on a narrow window, the backdrop window
  temporarily widens from 360 to 370 (outer width) so libadwaita 1.10's
  360px minimum preferences sheet fits without an Adwaita width warning.
- GTK 4.24 under bare Xvfb emits `gdk_frame_timings_submitted()` warnings when
  GtkPopover surfaces animate; the smoke script runs live menus/pickers and
  completion shots without `G_DEBUG=fatal-warnings` and keeps static surfaces,
  native dialogs and evaluation fatal-warning clean.
- Entry undo/redo tracks whole-entry snapshots rather than selection-aware
  character edits, and bracket-close skip-over pairing is partial.
- Math-fix / random-bit-flip logic outside these UI surfaces remains partial
  (the preference toggles are persisted and wired into the engine env).
