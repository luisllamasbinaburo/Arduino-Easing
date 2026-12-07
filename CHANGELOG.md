# Changelog

## 1.0.1 - 2026-12-07

- Initialize the current value and all constructor state deterministically.
- Preserve the default cubic IN-OUT curve and one-second duration.
- Remove unsequenced modifications from five polynomial functions.
- Evaluate the current transition before changing its destination.
- Make zero-duration transitions immediate and make Init cancel an active transition.
- Allow GetSetpoint() without an argument while retaining the legacy ignored argument.
- Fix and expand board-only Serial Plotter examples.
- Add native regression tests, reproducible SVG/CSV plots, CI and PlatformIO metadata.
- Document timing, retargeting and numeric limits while retaining the historical EasyingLib registry name.
- Check regenerated samples and subpixel geometry numerically across compilers while keeping SVG structure, text and styles exact.

## 1.0.0

- Original Arduino easing library.
