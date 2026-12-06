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
same samples. CI regenerates the files and checks for differences.
