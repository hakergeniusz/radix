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

Requires Blood 0.0.26 and the GTK4/libadwaita development packages used by
`blood-gtk` (plus GMP/MPFR for the numeric engine).

## Current status

- Six modes, keypads, history, persistence, i18n (en/pl/de/fr/es), formatting,
  arbitrary-precision numeric engine, converters and preferences are ported.
- Mobile-style conversion keypad rows and financial/programming/advanced
  layouts are wired.
- **Financial formula dialogs** (Ctrm, Ddb, Fv, Gpm, Pmt, Pv, Rate, Sln, Syd,
  Term) are now in-window form views: fields default to `0`, Cancel closes
  without changes, and Calculate validates numeric input, computes the
  formula, places the result in the entry and closes without adding history.
  The Fv vector (`−100`, `0.05`, `10`) produces `−1257.789253555`.
- **Insert Character Code** is wired for Programming: the Character field takes
  a Unicode scalar, Convert to is fixed at Unicode Code Point, and Insert puts
  the code point into the entry in the current number base (`A` → `65`
  decimal, `41` hexadecimal).
- Currency Conversion button in Financial mode switches to the Conversion
  mode with the Currency category selected.
- 9/9 Blood tests pass (`blood test --release`).

## Remaining gaps

- Live exchange-rate fetching (bundled snapshot is still used).
- f(x) and variable/constant popovers, factorize action, entry auto-completion.
- Nested preference/About/Shortcuts dialogs and appearance polish beyond the
  current ported views.
- Headless GTK smoke tests for the new dialog views.
