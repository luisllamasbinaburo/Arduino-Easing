# Arduino Easing

Smooth numeric transitions with 13 polynomial easing curves, without blocking your Arduino loop.

![Arduino Easing banner](docs/images/banner.svg)

[![CI](https://github.com/luisllamasbinaburo/Arduino-Easing/actions/workflows/ci.yml/badge.svg)](https://github.com/luisllamasbinaburo/Arduino-Easing/actions/workflows/ci.yml)
[![License: Apache-2.0](https://img.shields.io/badge/license-Apache--2.0-blue.svg)](LICENSE)

Set a destination, then read the interpolated value whenever your loop needs it.
Use the result for a display position, an LED brightness command, or another
numeric property. The library only calculates a value; your sketch controls
the output hardware.

- **Nonblocking:** elapsed time comes from `micros()`; no delays inside the library.
- **13 curves:** linear plus quadratic, cubic, quartic and quintic IN, OUT and IN-OUT.
- **Continuous retargeting:** a new destination starts from the value at that instant.
- **Small state:** floating-point values, a clock timestamp and a function pointer; no heap allocation.
- **Convenient syntax:** assign a destination with `=` and read with `GetValue()` or a float conversion.

## Contents

- [Quick start](#quick-start)
- [Installation](#installation)
- [How it works](#how-it-works)
- [Easing modes](#easing-modes)
- [Changing the destination](#changing-the-destination)
- [API reference](#api-reference)
- [Examples](#examples)
- [Platforms and timing](#platforms-and-timing)
- [Tests and simulator](#tests-and-simulator)
- [License](#license)

## Quick start

An Arduino Uno and USB cable are enough. No external components or wiring are
needed. Upload this complete sketch and open Serial Plotter at **115200 baud**:

```cpp
#include <EasingLib.h>

Easing easing(EASE_IN_OUT_CUBIC, 1000);

void setup() {
  Serial.begin(115200);
  easing.Init(0);
  easing.SetSetpoint(100);
}

void loop() {
  Serial.println(easing.GetValue());
  delay(10);
}
```

This is the [Minimal example](examples/Minimal/Minimal.ino). It moves from 0 to
100 in one second and then stays at 100. The delay only reduces serial traffic;
the library itself never waits. Remove or replace that delay when your application
has other work to do.

Write `Easing easing;` for the default constructor. `Easing easing();` declares
a function in C++ and cannot be used as an easing object.

## Installation

**Arduino IDE:** the historical library name is **EasyingLib**. Search for that
name in Library Manager. To install this checkout, download the repository ZIP
and use **Sketch > Include Library > Add .ZIP Library**, or copy it to your
sketchbook's `libraries/EasyingLib` directory. Include `EasingLib.h` in your sketch.

**PlatformIO:** use the repository URL in your existing project's `platformio.ini`:

```ini
lib_deps =
    https://github.com/luisllamasbinaburo/Arduino-Easing.git
```

There are no external library dependencies. The `EasyingLib` metadata name is
retained for compatibility; the C++ class is `Easing`. This checkout contains
version 1.0.1. Registry publication requires a release tag.

## How it works

Each object stores a starting value, a destination, a start time and a duration.
`GetValue()` evaluates the chosen curve at the current normalized elapsed time:

```text
t = elapsed_microseconds / duration_microseconds
value = start + (destination - start) * curve(t)
```

At or after the duration, the result becomes exactly the destination. A fresh
object starts at zero; `Init(value)` immediately sets both the current value and
the destination and cancels any active transition. Duration zero jumps directly
to the next destination.

The default is **EASE_IN_OUT_CUBIC over 1000 ms**. Each new destination receives
the full configured duration, regardless of the distance to travel. This is
time-based interpolation, so the speed changes when the distance changes.

![Linear and IN-OUT easing orders](docs/images/easing-orders.svg)

The plots are generated with the production library, not separate approximations.
Their normalized samples are available in [modes.csv](docs/images/modes.csv).

## Easing modes

| Family | IN | OUT | IN-OUT |
| --- | --- | --- | --- |
| Linear | `LINEAR` | Same linear curve | Same linear curve |
| Quadratic | `EASE_IN_QUAD` | `EASE_OUT_QUAD` | `EASE_IN_OUT_QUAD` |
| Cubic | `EASE_IN_CUBIC` | `EASE_OUT_CUBIC` | `EASE_IN_OUT_CUBIC` |
| Quartic | `EASE_IN_QUART` | `EASE_OUT_QUART` | `EASE_IN_OUT_QUART` |
| Quintic | `EASE_IN_QUINT` | `EASE_OUT_QUINT` | `EASE_IN_OUT_QUINT` |

**IN** starts slowly. **OUT** ends slowly. **IN-OUT** does both. Increasing the
polynomial order makes the ends flatter and the middle steeper. These modes
do not overshoot their endpoints for finite, representable inputs.

<details>
<summary>All 13 curves, sampled over one second</summary>

![All easing modes](docs/images/all-modes.svg)

</details>

## Changing the destination

Calling `SetSetpoint(newValue)` evaluates the old transition before starting a
new one. The new transition begins at the current value, even if the sketch
has not called `GetValue()` recently. Repeating the same destination updates
the value without restarting the transition.

![Changing a destination during a transition](docs/images/retargeting.svg)

Position remains continuous when retargeting. Velocity can change: the library
does not preserve the previous curve's slope or plan motion with acceleration
limits. The [Retargeting example](examples/Retargeting/Retargeting.ino) demonstrates
changes before the previous transition finishes. Its timing differs from the
documentation plot, whose exact samples are in [retargeting.csv](docs/images/retargeting.csv).

## API reference

| Member | Behavior |
| --- | --- |
| `Easing()` | Zero initial value, cubic IN-OUT mode, 1000 ms duration |
| `Easing(ease_mode mode, unsigned long millisInterval)` | Choose mode and duration in milliseconds; initial value is zero |
| `void Init(float value)` | Immediately set current value and destination; cancel an active transition |
| `float SetSetpoint(float value)` | Change destination and return the value at the time of the call |
| `float operator=(float value)` | Same operation as `SetSetpoint(value)` |
| `float GetSetpoint(float value = 0.0f)` | Return destination; optional legacy argument is ignored |
| `float GetValue()` | Evaluate and return the current interpolated value |
| `operator float()` | Same operation as `GetValue()` |
| `void SetMillisInterval(unsigned long interval)` | Set duration in milliseconds |
| `void SetMicrosInterval(unsigned long interval)` | Set duration directly in microseconds |
| `void SetMode(ease_mode mode)` | Set the easing curve; invalid values leave the current mode unchanged |

`ease_mode` is the enum in the mode table. The public `Easing::EasingFunction`
typedef is a `float (Easing::*)(float)` member-function pointer type; there is no
public setter for a custom curve.

Changing mode or duration during an active transition applies it to the original
start value and timestamp. This can cause a jump. Configure them before setting
a new destination when continuity matters. An invalid constructor mode falls
back to cubic IN-OUT.

## Examples

All sketches need only a board and USB cable and print at 115200 baud.

| Sketch | What it demonstrates |
| --- | --- |
| [Minimal](examples/Minimal/Minimal.ino) | One complete transition from zero to 100 |
| [Example](examples/Example/Example.ino) | A repeating sequence of eight destinations |
| [CompareModes](examples/CompareModes/CompareModes.ino) | Cubic IN, OUT and IN-OUT side by side |
| [Retargeting](examples/Retargeting/Retargeting.ino) | A new destination every 600 ms during one-second transitions |

## Platforms and timing

`architectures=*` reflects the use of standard floating-point arithmetic and the
Arduino `micros()` clock. CI compiles every example for these representative boards:

| Target | Board identifier |
| --- | --- |
| Arduino Uno / AVR | `arduino:avr:uno` |
| NodeMCU / ESP8266 | `esp8266:esp8266:nodemcuv2` |
| ESP32 Dev Module | `esp32:esp32:esp32` |
| Native C++11 or newer | CMake tests with a simulated clock |

- Call `GetValue()` when you need an updated output. No background interrupt updates it.
- Keep the elapsed time between a transition start and its evaluation shorter
  than one full `unsigned long` clock cycle. On boards with a 32-bit `micros()`
  result that cycle is about 71.6 minutes. Unsigned subtraction handles one rollover
  when the actual elapsed interval remains below a full cycle.
- Millisecond durations are multiplied by 1000 without validation. On 32-bit
  targets, use at most **4,294,967 ms** to avoid arithmetic overflow. Timer resolution
  depends on the board; requesting one microsecond does not guarantee that resolution.
- Values use `float`. Supply finite inputs and keep their difference within the
  representable range. The library does not clamp values, handle NaN, or convert units.
- Reading from one context and updating from another requires your own synchronization.
- A smooth numeric command does not provide feedback control, motion safety, or
  motor acceleration limits. Any integer conversion and hardware output belongs to the sketch.
- Compilation checks verify portability; they do not measure performance on physical boards.

## Tests and simulator

Build the native regression suite and simulator from the repository root:

```sh
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

The suite compiles `src/EasingLib.cpp` with only the clock replaced. It checks all
13 curves against independent power formulas in both directions, initialization
on nonzero memory, defaults, retargeting without recent polling, repeated targets,
immediate initialization, zero duration, both duration setters, clock rollover
and legacy API compatibility.

The [simulator README](tools/simulator/README.md) explains how to regenerate the
SVGs and CSVs. CI compares SVG structure, text and styles exactly, allowing at most
0.001 pixel difference in path coordinates. CSV samples use an absolute tolerance
of 0.0001. These tolerances allow the final decimal places of native `float`
arithmetic to differ between compilers while checking the actual plotted results.

With `arduino-cli` and an installed core, compile any example from the root:

```sh
arduino-cli compile --fqbn arduino:avr:uno --library . --warnings all examples/Minimal
```

See [CHANGELOG.md](CHANGELOG.md) for the version history.

## License

[Apache License 2.0](LICENSE). Created by [Luis Llamas](https://www.luisllamas.es).
