# Native easing simulator

This program compiles the actual `src/EasingLib.cpp`. A replacement `micros()`
clock supplies deterministic timestamps; the easing equations are not duplicated.
It generates four SVGs and two CSVs in an existing output directory.

From the repository root:

```sh
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Generate the documentation images on Windows with the Visual Studio generator:

```powershell
.\build\tools\simulator\Release\easing_simulator.exe docs/images
```

With a single-configuration generator on Linux or macOS:

```sh
./build/tools/simulator/easing_simulator docs/images
```

`modes.csv` contains 101 samples for each of the 13 modes over a one-second
transition from zero to one. `retargeting.csv` records cubic transitions with
destination changes at 0.6 and 1.5 seconds. The curves are generated from these
same samples. CI regenerates the files in a temporary directory and compares SVG
structure, text and styles exactly. Path coordinates may differ by at most
0.001 pixel, compared as exact decimals. CSV values use an absolute tolerance of 0.0001.
MSVC and GCC can differ in the last decimal places of `float` arithmetic.
Headers, file names, row counts, column counts and finite values are checked too.

To compare an independently generated directory locally:

```sh
python tools/simulator/check_assets.py docs/images build/generated-images
```
