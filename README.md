# Radix

**Radix** (`io.github.hakergeniusz.Radix`) is an independent desktop
calculator for Linux, written in Rust. It is a **clean-room, black-box
rewrite of GNOME Calculator**: its behavior was specified from
black-box observation of the original (owner-provided screenshots and
interaction evidence) and documented in `docs/`; no code, architecture,
or branding is derived from any other calculator.

## Features

- **Six modes** — Basic, Advanced, Financial, Programming, Keyboard, and
  Conversion — with per-mode window widths and live switching
  (Ctrl+Alt+B/A/F/P/K/C).
- **History-centric workflow** — every evaluated equation becomes a history
  row; results re-render live when the result format, grouping, or number
  base changes.
- **Arbitrary-precision arithmetic** — exact rationals where possible
  (`1÷3×3 = 1` exactly), high-precision transcendentals, no overflow
  (`171!`, `2^1024` are fine), complex results (`sqrt(-1) = i`).
- **Percent grammar** with the documented relative-base model.
- **Bitwise operations** with a selectable word size (8/16/32/64-bit) and
  base re-rendering (binary/octal/decimal/hex).
- **Unit & currency conversion** — 14 categories, live exchange rates,
  temperature affine maps, number-base conversions.
- **Financial formulas** via form dialogs.
- **Four result formats** — Automatic, Fixed, Scientific, Engineering — with
  decimals/trailing-zero/grouping preferences.
- **Graceful persistence** — mode, history, conversion units, window size,
  color scheme, and preferences are restored on relaunch.
- Light/dark themes with live re-theme, keyboard shortcuts throughout,
  clipboard, character-level undo/redo.

## Localization

The UI is available in English, Polish, German, French and Spanish.
The language follows `RADIX_LANG` (explicit override) → `LANGUAGE` →
`LC_ALL` → `LC_MESSAGES` → `LANG` (like gettext); set `RADIX_LANG=pl` (or `de`, `fr`, `es`, `en`) to override it. Strings live in
`src/i18n.rs` — one match per language, keyed by the English source string,
with English as the fallback. A locale of C/POSIX disables translations entirely (English), matching gettext. Layout notes for translators: every
translation must keep the same `{}` placeholders in the same order as the
English source. Unit and currency name tables and the engine's constant
catalog are not translated (they are data, not UI chrome).

## Building

Requirements: Rust ≥ 1.85, GTK4 ≥ 4.14, libadwaita ≥ 1.5, `pkg-config`.

```sh
cargo build --release
./target/release/radix
```

Run the test suite:

```sh
cargo test --locked
```

## Repository layout

| Path | Content |
|---|---|
| `docs/` | the approved behavioral specification (sole source of truth) |
| `crates/radix-engine/` | expression engine: parser, numerics, formatting |
| `src/` | the GTK4/libadwaita application |
| `data/` | desktop entry, AppStream metadata, original icon artwork |
| `packaging/` | Debian, Fedora, Arch, Flatpak packaging |
| `IMPLEMENTATION_PLAN.md` / `IMPLEMENTATION_DECISIONS.md` / `IMPLEMENTATION_QUESTIONS.md` | process documents |
| `THIRD_PARTY_LICENSES.md` | dependency licence inventory |

## Licence

The Blood rewrite fork under `blood/` is licensed under **MITNC-1.0-Contributor (MIT + NO CLAUDE)** (see `LICENSE`). The original Radix code and `blood-gtk` remain under the MIT License; their notices are preserved in `NOTICE`, `LICENSES/` and `THIRD_PARTY_LICENSES.md`. Third-party dependencies have their own licences.

MITNC-1.0-Contributor excludes Anthropic PBC and its affiliates from using
the work, including for model training, evaluation, or product use.
Independent users may still use Claude and Claude Code for their own
non-Anthropic work in ephemeral sessions. See [`AGENTS.md`](AGENTS.md) for the
practical Claude and AI-agent rules.

