#include "EasingLib.h"
#include <cmath>
#include <cstring>
#include <iostream>
#include <limits>
#include <new>
#include <type_traits>

namespace {
int failures = 0;
void check(bool condition, const char* message) {
    if (!condition) { std::cerr << message << '\n'; ++failures; }
}
void near(float actual, float expected, const char* message) {
    check(std::fabs(actual - expected) < 0.00005f, message);
}
float expected(ease_mode mode, float t) {
    if (mode == LINEAR) return t;
    const int index = static_cast<int>(mode) - 1;
    const int degree = index / 3 + 2;
    const int direction = index % 3;
    if (direction == 0) return static_cast<float>(std::pow(t, degree));
    if (direction == 1) return 1 - static_cast<float>(std::pow(1 - t, degree));
    return t < 0.5f ? static_cast<float>(std::pow(2 * t, degree)) / 2
                    : 1 - static_cast<float>(std::pow(2 * (1 - t), degree)) / 2;
}
}

int main() {
    std::aligned_storage<sizeof(Easing), alignof(Easing)>::type storage;
    std::memset(&storage, 0x7f, sizeof storage);
    Easing* fresh = new (&storage) Easing;
    near(fresh->GetValue(), 0, "Default object must initialize its current value");
    near(fresh->GetSetpoint(), 0, "Default setpoint");
    fresh->~Easing();
    Easing explicitMode(LINEAR, 1000);
    near(explicitMode.GetValue(), 0, "Parameterized object initializes its value");

    // Independent power formulas check all modes, both halves and both directions.
    for (int mode = LINEAR; mode <= EASE_IN_OUT_QUINT; ++mode) {
        for (int direction = 0; direction < 2; ++direction) {
            setSimulatedMicros(100);
            Easing easing(static_cast<ease_mode>(mode), 1000);
            easing.Init(direction ? 20.0f : -10.0f);
            easing.SetSetpoint(direction ? -10.0f : 20.0f);
            float previous = easing.GetValue();
            for (unsigned long sample = 0; sample <= 100; ++sample) {
                setSimulatedMicros(100 + sample * 10000UL);
                const float value = easing.GetValue();
                const float position = expected(static_cast<ease_mode>(mode), sample / 100.0f);
                near(value, direction ? 20 - 30 * position : -10 + 30 * position, "Mode curve");
                check(direction ? value <= previous + 0.00005f : value >= previous - 0.00005f, "Monotonic curve");
                previous = value;
            }
            setSimulatedMicros(2000100UL);
            near(easing.GetValue(), direction ? -10.0f : 20.0f, "Endpoint remains stable");
        }
    }
    setSimulatedMicros(0);
    Easing defaults;
    defaults = 8;
    setSimulatedMicros(250000);
    near(static_cast<float>(defaults), 0.5f, "Default mode is cubic in-out over one second");

    setSimulatedMicros(0);
    Easing retarget(LINEAR, 1000);
    retarget.SetSetpoint(10);
    setSimulatedMicros(500000);
    near(retarget.SetSetpoint(20), 5, "Retarget evaluates the old transition before restarting");
    setSimulatedMicros(1000000);
    near(retarget.SetSetpoint(20), 12.5f, "Repeated targets do not restart the transition");
    near(retarget.GetSetpoint(999), 20, "Legacy getter argument is still accepted and ignored");
    retarget.Init(7);
    setSimulatedMicros(4000000);
    near(retarget.GetValue(), 7, "Init cancels an active transition");

    retarget.SetMicrosInterval(0);
    near(retarget.SetSetpoint(30), 30, "Zero duration completes immediately");
    retarget.Init(0);
    retarget.SetMicrosInterval(100);
    setSimulatedMicros(0);
    retarget.SetSetpoint(10);
    setSimulatedMicros(50);
    near(retarget.GetValue(), 5, "Microsecond interval");
    retarget.Init(0);
    retarget.SetMillisInterval(2);
    setSimulatedMicros(0);
    retarget.SetSetpoint(10);
    setSimulatedMicros(1000);
    near(retarget.GetValue(), 5, "Millisecond interval");

    const unsigned long maximum = std::numeric_limits<unsigned long>::max();
    setSimulatedMicros(maximum - 49);
    Easing rollover(LINEAR, 1);
    rollover.SetMicrosInterval(100);
    rollover.SetSetpoint(10);
    setSimulatedMicros(0);
    near(rollover.GetValue(), 5, "Clock subtraction survives unsigned wraparound");
    setSimulatedMicros(50);
    near(rollover.GetValue(), 10, "Completion after unsigned wraparound");

    setSimulatedMicros(0);
    Easing invalid(static_cast<ease_mode>(13), 1000);
    invalid.SetSetpoint(8);
    setSimulatedMicros(250000);
    near(invalid.GetValue(), 0.5f, "Invalid constructor mode keeps a safe cubic fallback");
    if (failures) return 1;
    std::cout << "All easing regression checks passed.\n";
}
