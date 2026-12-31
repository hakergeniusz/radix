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
- Native GMenu popovers: mode menu and primary menu use radio indicators for Mode and Result
  Format, bold section headers ("Result Format"), right-aligned
  accelerators, and `:close`-only window decorations.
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
  Ctrl+B/O/D/H switch bases. Buttons carry the reference localized tooltip
  inventory (incl. live Deg/Rad/Grad angle tooltip); pair buttons insert
  `()`, `[]`, `||` at the current caret (mid-text or replacing a selection)
  with the caret between the brackets and exact Delete/Insert `EditOp`
  recording; ↑n/↓n arm superscript/subscript digit entry and Ctrl+E inserts
  `×10` with superscript input; `]` skips a pending `⌋`/`⌉` closer.
- Conversion mode lands on the reference fresh default Angle with Degrees
  (Decimal) → Radians, with the reference stacked layout: a flat category
  dropdown and two large editable value rows, each with its unit dropdown.
  The last-edited row becomes the source and the other row the live target;
  changing a row's unit makes that row the target, and an unparseable source
  shows `Error` (a unit change while unparseable resets both rows to `0`).
  Category switches carry the target number into both rows and reset units;
  C zeroes both rows with bottom as source, and ⇅ swaps units while preserving
  the top number. Source literals use the reference strict per-category parse
  (not full expression evaluation), including fractional number-base renders,
  and DMS literals render/parse per the reference grammar. Category and unit
  dropdowns are anchored popovers; long unit lists (notably currencies) show an
  auto-focused search field with case-insensitive filtering and a check mark on
  the current unit. The Angle `°′″` slot inserts separators in order, DMS
  literals parse to degrees, and a DMS target renders as `D°M′S″`. Keypad
  digits/dot, DMS glyphs, backspace, and temperature `+/−` operate on the
  caret/selection of whichever value row is focused (both rows are editable);
  live target recomputation hardcodes 9 decimals / no trailing zeroes / no
  grouping exactly like the reference `ConversionPane::recompute`, while
  conversion-expression history rows honor the display preferences.
- History rows are a scrolling, bottom-anchored list; clicking a row restores
  its equation, Alt+←/Alt+→ walk history with reference index semantics, and
  Keyboard-mode Up on an empty entry recalls the last result. Undo/redo and
  history recall restore the caret to the edit boundary. Rows store the
  reference compact values (shared state.json schema) and re-render live,
  including per-row full-equation tooltips, when Result Format, decimals,
  trailing zeroes, grouping, or the Programming base changes; a result shown
  in the entry after `=` re-renders with the same format change.
- **Help (F1)** is a standalone native 700×560 `AdwWindow` with an
  `AdwHeaderBar`, live search and the reference's grouped sections; the
  in-window Blood view remains as the headless/`--screenshot` fallback.
- **Financial formula dialogs** and **Insert Character Code** are native
  `AdwDialog` sheets with validation, payload round-trips and caret-aware
  insertion; in-window forms remain as headless fallbacks.
- The mode menu matches reference order with radio state and accelerator
  labels; main-menu accelerators and F1/Ctrl+,/Ctrl+?/Ctrl+Alt+* are wired.
- Color scheme follows `--dark`/`--light`, persisted `color_scheme`, or the
  system scheme; UI language follows `RADIX_LANG`/`LANGUAGE`/`LC_ALL`/
  `LC_MESSAGES`/`LANG`.
- Entry undo/redo uses the reference character-level `EditOp` insert/delete
  log (insertions, deletions, selection replacements, fresh-start stack clear,
  and op-boundary caret placement) rather than entry snapshots; keypad
  tokens/pairs and keyboard remaps insert at the caret or replace selections,
  and keyboard `]` skips over a pending `⌋`/`⌉` auto-pair closer. Math fixes
  (2+2=5, 1+1=3, 9+10=21, division by zero = 67) and opt-in random bit flips
  (reference threshold/position/UTF-8-discard logic wired into evaluation)
  are ported from the reference engine/chaos sources.
- Blood tests pass (`blood test --release`), including headless UI tests,
  rates/cache, picker catalog, currency completion, DMS parse/render/
  conversion edge vectors, conversion role/reset/category/swap state tests,
  conversion caret/selection insertion and reference rounding vectors,
  EditOp diff/undo/redo and mid-text pair vectors, math-fix/chaos vectors,
  history-cycle/caret, factorization, formula/char-code wire data and
  user-function vectors.
- CLI flags for smoke/debug: `--screenshot PATH`, `--mode basic|advanced|
  financial|programming|keyboard|conversion`, `--view prefs|favorites|about|
  shortcuts|help|formula|charcode|fx|vars`, `--formula ID`, `--entry TEXT`,
  `--dark`, `--light`, `--width`, `--height`, `--version`.

## Remaining gaps

- Conversion keypad insertion appends to the active row rather than tracking
  the GtkEntry caret/selection inside a value entry (typed keyboard editing
  keeps native caret/selection behavior); conversion display honors the
  Number-of-Decimals preference where the Rust source hardcodes 9.
- Window geometry matches the reference X11 surfaces: narrow modes 360px outer
  (350px content), wide modes 710px outer (700px content), Keyboard 700px.
  Programming keeps the compact 700px content width instead of reproducing the
  reference's natural-width oversize from its bit-panel cells.
- The Help topic rows are search-only (the reference has no article pages
  either); formula/charcode native dialogs have headless fallback pages.
- GTK 4.24 under bare Xvfb emits `gdk_frame_timings_submitted()` warnings when
  GtkPopover surfaces animate; the smoke script runs live menus/pickers and
  completion shots without `G_DEBUG=fatal-warnings` and keeps static surfaces,
  native dialogs and evaluation fatal-warning clean.
- Caret position is restored after undo/redo/history recall via a deferred
  GTK position set computed from the `EditOp` boundary; clearing a value in
  Conversion mode shows `Error` (matching the reference parser) rather than
  treating an empty field as zero.
- Keypad pair buttons insert at the end and place the caret between the pair;
  arbitrary mid-text pair insertion at the reference caret is not fully modeled.
- Native conversion category and unit popovers use the shared GTK menu/popover
  paths; currency names come from the bundled snapshot plus live rates cache.
