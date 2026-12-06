#ifndef EASING_NATIVE_ARDUINO_H
#define EASING_NATIVE_ARDUINO_H
// Only the clock is replaced. Production EasingLib.cpp remains unchanged.
unsigned long micros();
void setSimulatedMicros(unsigned long value);
#endif
