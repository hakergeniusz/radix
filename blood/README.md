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
- **Help (F1)** is a standalone native 700×560 `AdwWindow` ("Radix Help") with
  an `AdwHeaderBar`, search entry and the reference's two grouped sections
  (User Interface / Equations); search filters topic rows and hides empty
  section headers. The in-window Blood view remains as the headless/`--screenshot`
  fallback.
- **Financial formula dialogs** (Ctrm, Ddb, Fv, Gpm, Pmt, Pv, Rate, Sln, Syd,
  Term) are native 340px `AdwDialog` sheets: wrapped description, labeled
  entries (first field pre-focused with its "0" selected), inline red
  validation error, Cancel/Calculate. Calculate runs the ported formula,
  fills the entry with the formatted result and closes without adding a
  history row; errors keep the sheet open. **Insert Character Code** is a
  native 300px sheet (Character entry + Unicode Code Point dropdown +
  Cancel/Insert); Insert writes the code point in the current base at the
  caret. Both keep the in-window Blood forms as the headless fallback.
- The mode menu matches the reference order (Basic, Advanced, Financial,
  Programming, Keyboard, Conversion) with radio state and right-aligned
  `Ctrl+Alt+*` accelerator labels; the main menu shows its accelerators and
  F1/Ctrl+,/Ctrl+?/Ctrl+Alt+* keys are wired.
- Fallback in-window Help/formula/character-code/picker pages remain wired
  for the headless test backend and `--screenshot` CLI captures.
- Color scheme follows `--dark`/`--light`, persisted `color_scheme`, or the
  system scheme; UI language follows `RADIX_LANG`/`LANGUAGE`/`LC_ALL`/
  `LC_MESSAGES`/`LANG`.
- 17/17 Blood tests pass (`blood test --release`), including headless
  `adw.app.TestBackend` UI tests, rates parsing/cache helpers, picker catalog
  and currency autocompletion tests, factorization vectors, formula/char-code
  wire-data and user-function definition/call vectors.
- CLI flags for smoke/debug: `--screenshot PATH`, `--mode basic|advanced|
  financial|programming|keyboard|conversion`, `--view prefs|favorites|about|
  shortcuts|help|formula|charcode|fx|vars`, `--formula ID`, `--entry TEXT`,
  `--dark`, `--light`, `--width`, `--height`, `--version`.

## Remaining gaps

- The Conversion pane still uses stacked AdwComboRow selectors instead of the
  reference's flat category dropdown plus per-row unit popovers; only the
  source row is editable (the target row is read-only), swap/role semantics
  are simplified, and DMS `°′″` input/parsing/rendering and unit-search
  popovers are not implemented.
- History rows are display-only (not clickable to restore an equation), and
  Alt+←/→ history cycling is not wired.
- Narrow modes (Basic/Conversion) request a 370px outer window: GTK4/X11 CSD
  reserves ~10px, leaving the 360px content width that libadwaita 1.10's
  PreferencesDialog minimum sheet needs. Preferences no longer resizes the
  backdrop while opening/closing; the window keeps a stable width. On a
  compositor that maps the default size to the client area this is ~10px
  wider than the reference's 360 code constant, an accepted environment
  compensation.
- GTK 4.24 under bare Xvfb emits `gdk_frame_timings_submitted()` warnings when
  GtkPopover surfaces animate; the smoke script runs live menus/pickers and
  completion shots without `G_DEBUG=fatal-warnings` and keeps static surfaces,
  native dialogs and evaluation fatal-warning clean.
- Entry undo/redo tracks whole-entry snapshots rather than selection-aware
  character edits, and bracket-close skip-over pairing is partial.
- Math-fix / random-bit-flip logic outside these UI surfaces remains partial
  (the preference toggles are persisted and wired into the engine env).
