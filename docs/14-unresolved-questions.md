# 14 — Unresolved Questions Register

Open items, blocking reason, and impact. Process-facing; each item names the
spec sections it touches. Status: **OPEN** (not determinable this session) /
**ENV** (blocked by the Xvfb/no-WM/portal environment) / **OOS** (out of
scope per brief or deliberately not probed to avoid destructive setup).

| # | Question | Touches | Status | Impact if answered differently |
|---|---|---|---|---|
| 1 | Automatic-format switch-over threshold (when plain becomes scientific) | 07 §1 | OPEN | display-only; affects T048 acceptance band |
| 2 | Scientific small-integer exemption bound (9, 6 plain; 99 scientific; 10–98 boundary) | 07 §1 | OPEN | display-only |
| 3 | Fixed-format wide-integer ellipsis rule (position, digit count) | 07 §1 | OPEN | display-only |
| 4 | Number-of-Decimals preference min/max (only 6 and 9 exercised) | 07 §2 | OPEN | formatting edge behavior |
| 5 | Sundry f(x) category contents | 05 §1 | OPEN | function inventory gap |
| 6 | Electromagnetism constants member list | 05 §3 | OPEN | constants inventory gap |
| 7 | ⌊⌋/⌈⌉ floor/ceiling glyph syntax (typed closing forms errored) | 03 §2 | OPEN | grammar for glyph brackets |
| 8 | Purpose/semantics of subscript entry (↓n / Alt+digits) | 03 §2 | OPEN | grammar completeness |
| 9 | Implicit multiplication (`2pi`, `2(3)`) support | 03 §3 | PARTIAL | `5√5` = 5×√5 now accepted; other juxtaposition still ParseError |
| 10 | Case-insensitivity of typed names (mixed/upper) | 03 §8, 05 §2 | OPEN | parser detail |
| 11 | Whitespace grammar boundaries | 03 §8 | OPEN | parser detail |
| 12 | Bit panel interactivity (cells look interactive; two click attempts didn't toggle) | 02 §8.4 | OPEN | programming-mode UI behavior |
| 13 | Currency Display pref observable effect | 06 §6, 07 §8 | OPEN | settings wiring |
| 14 | Favorite Currencies effect on dropdowns/completion | 06 §6 | OPEN | settings wiring |
| 15 | Show-Currencies options beyond "All" (clipped off-screen; popover wouldn't scroll) | 02 §4 | ENV | settings completeness |
| 16 | Color-scheme source resolution order (dark at launch under 'default'; live 'default' renders light) | 11 §6, 01 §6 | ENV | theme-plumbing parity |
| 17 | Exchange-rate refresh feedback (success vs cached; interval mechanics) | 06 §6 | ENV | rates UX parity |
| 18 | Unit-list ordering rule (mostly large→small w/ exceptions) | 06 §4 | OPEN | list order fidelity |
| 19 | Search-field threshold in unit dropdowns (4 items none; long lists yes) | 06 §4 | OPEN | dropdown UX |
| 20 | Multi-window behavior (New Window/Ctrl+N; single-instance handoff hint in E025) | 08 §9 | OPEN | window model |
| 21 | Clear-History undo-ability | 08 §5 | OPEN | undo scope |
| 22 | Variables/constants persistence across restart | 05 §4 | OPEN | persistence scope |
| 23 | Variable name rules & name collisions | 03 §6 | OPEN | parser detail |
| 24 | Result-Format setting persistence across restart (direct check) | 09 §3 | OPEN | persistence scope |
| 25 | History length cap | 09 §2 | OPEN | memory/UI behavior at scale |
| 26 | Alt+←/→ equation navigation (listed in shortcuts) | 08 §1 | OPEN | shortcut parity |
| 27 | Un-exercised Keyboard-Entry shortcuts (Ctrl+2/R/I/P/T/E/', Alt+digits, Ctrl+digits, Ctrl+−) | 08 §1 | OPEN | shortcut parity |
| 28 | Escape on entry: selection-clear observed; full display-clear behavior | 08 §2 | OPEN | input detail |
| 29 | Financial formulas beyond the single Fv vector (sign/direction conventions) | 04 §7 | OPEN | financial correctness |
| 30 | Complex-arithmetic surface beyond sqrt(-1)=i | 04 §1 | OPEN | numeric domain |
| 31 | Grad-mode trig vectors | 04 §4 | OPEN | angle-unit completeness |
| 32 | Negative zero / infinity / NaN rendering | 04 §1, 07 §10 | OPEN | display of degenerate values |
| 33 | First-launch fresh-profile shape (empty history? default prefs? default mode?) | 09 §6 | OOS | onboarding defaults; would require wiping app state |
| 34 | Command-line interface (e.g. solve flags) | 00 §4 | OOS | out of brief scope |
| 35 | Localization (grouping shape, translated strings, RTL) | 00 §4 | OOS | single-locale session |
| 36 | Accessibility semantics (AT-SPI tree, announcements) | 00 §4 | OOS | not probed |
| 37 | WM-dependent behaviors (maximize, drag-resize, modal parenting) | 01 §6 | ENV | windowing parity |
| 38 | Custom function builder flow (arg stepper + ⊕) | 05 §6 | OPEN | feature surface |
| 39 | rand distribution/period | 04 §9 | OPEN | non-deterministic function detail |
| 40 | Whether variable redefinition re-renders history (formula vs value semantics) | 04 §10 | OPEN | evaluation model |
| 41 | Popover flip/scroll policy (long popover clipped, no scroll observed) | 01 §6, 02 §4 | ENV | popover sizing behavior |
| 42 | Keypad carousel wheel-vs-dots page flipping at wide width (dots hidden?) | 02 §8 | OPEN | carousel behavior detail |
| 43 | History auto-scroll-to-newest rule | 09 §2 | OPEN | list behavior detail |

## Triage summary

- **Display-boundary items (1–4)**: resolvable with a handful of targeted
  vectors (binary search over magnitudes); recommended first follow-up.
- **Inventory gaps (5, 6)**: one popover walk each.
- **Grammar gaps (7–11)**: small typed-probe battery.
- **ENV items (15–17, 37, 41)**: need a WM-equipped or portal-fidelity
  environment; the no-WM Xvfb session cannot decide them.
- **OOS (33–36)**: outside this investigation's constraints by design.

## Implementation follow-up (2026-11-27)

The rows above still record the state of the original black-box investigation.
The following items were subsequently implemented from *official GNOME help*
(`help.gnome.org`, gnome-51) rather than from a new black-box probe:

- **#12** Programming bit cells are clickable and toggle the corresponding bit
  of the entry value.
- **#38** The f(x) builder is wired: it inserts a `name(p;q) = ` template,
  the engine stores `name(p;q)=body @ description` definitions, and defined
  functions are listed under "Defined" in the f(x) popover.
- **New (official help, "Using the History View")**: clicking a history row
  loads its equation back into the entry. The original investigation recorded
  the reference app's rows as inert (doc 12 T076); this is a deliberate
  documentation-led extension, not a black-box parity claim.
- **New (official help, "Using the Keyboard")**: typing `**` inserts `^`.
- **New (official help, "Variables and Constants")**: the documented glyphs
  `c₀`, Cyrillic `е` and `Nᴀ` now parse, alongside the legacy ASCII aliases.

## Implementation follow-up (2026-12-15): display shadow and animations

Owner-directed visual fix plus an animation pass, measured against the
installed reference app (51.1) in a fresh Xvfb session at 60 fps (same rig
family as doc 17; light and dark themes both sampled). Process-facing record
like the section above; the original investigation rows are unchanged.

- **Display-card shadow removed.** `.display-card` (both variants) and
  `.conv-pane` no longer carry a `box-shadow`. The flush Basic card's
  `0 4px 10px alpha(black, 0.45)` blur rendered as a dark gradient band
  across the middle of the window between the entry strip and the keypad;
  the reference app's display area ends at a hairline with no such band.
  This supersedes the "darkened ~12px bands" reading in doc 11 §3's palette
  notes, which the scan had attributed to the original.
- **Button state transitions (~150 ms ease-out).** In the reference app a
  digit button's background eases over ~9–10 frames at 60 fps on hover
  (210→200), press (→180) and release (→200). Radix already eased hover and
  release, but the digit/equals `:active` gradients swapped in one frame
  (88→68); `.radix-btn`, `.inverse-toggle` and `.history-row` now carry an
  explicit `background-color/background-image 150ms ease-out` transition,
  and the press ramp measures multi-frame like the original's.
- **Picker popover page slides (200 ms).** Drilling from a category to its
  function/constant list slides the new page in from the right over
  ~11 frames in the reference app; the back row slides back. Radix's
  f(x)/x popover stacks now use `SlideLeftRight`/`SlideRight` at 200 ms for
  drill/back, while search-driven switches stay instant. (Visual frames:
  both apps' drill sequences were compared frame-by-frame in Xvfb.)
- **Already matching, verified unchanged:** mode switches are instant in
  both (doc 17 §2.1 — stacks stay `None`); evaluation/history insertion is
  a single-frame change in both; menus/popovers appear in one frame in
  both; Preferences/About present as bottom-sheet AdwDialog slides in both
  (same stock libadwaita); the header focus-ring fade is stock GTK in both.
- **Not cloned:** the reference app's paged keypad carousel below ~700 px
  window width (leftward/rightward page slides). At the default wide
  widths it shows the single full grid of doc 16 §2, which Radix keeps; the
  below-700 carousel would contradict that layout, so only the in-widget
  animations above were cloned.
- **Mode-switch animations (owner-directed, superseding doc 17 §6).** Doc 17
  measured the reference app's mode switches as instant and advised adding
  nothing; at the owner's request Radix animates every post-restore switch.
  Same-width edges slide the keypad stack carousel-style between the wide
  pads (Advanced↔Financial↔Programming↔Keyboard, ~200 ms, direction by mode
  order) and crossfade the calc/conversion stack at the shared 360px width
  (Basic↔Conversion). Width-changing edges (Basic↔wide modes,
  Conversion↔wide modes) switch instantly and fade the stack in at the
  final geometry over 200 ms (ease-out tick, generation-guarded): an
  earlier same-width-only version left those edges instant and the owner
  reported them unanimated (2026-12-16); a plain instant resize + crossfade
  instead stretched the outgoing pad at the new width (Xvfb captures,
  PR #15), a tick-driven width morph cannot hold intermediate widths
  because the window follows the new pad's natural width immediately
  (measured Xvfb, 2026-12-16), and those edges are instant in the reference
  app too (doc 17 §2.1), so the fade is an owner-directed polish beyond
  reference parity. Startup
  restore switches instantly (animations enable only after restore).
  Switching into Keyboard keeps the keypad stack mapped with its height
  locked at the outgoing pad's until the slide finishes, then hides it
  under a switch-generation guard (CodeRabbit finding on PR #15: GTK runs
  no transition on an unmapped stack, and an unlocked stack collapses to
  the empty page instantly). Measured after the change:
  Advanced→Keyboard spans 14 frames, Advanced→Financial spans
  13 frames, Basic→Conversion ~14 frames, Basic→Advanced ~10 frames
  (fade-in ramp after the 2026-12-16 change; 2 frames before it).
- **No `unsafe` remains.** The sole `unsafe` block (`std::env::set_var` for
  the `GSK_RENDERER` pin, edition 2024) is replaced by a re-exec with the
  variable preset in the child's environment, before GTK initialization;
  `--version` and GUI launches are unaffected.
