#include "Arduino.h"
namespace { unsigned long clockValue = 0; }
unsigned long micros() { return clockValue; }
void setSimulatedMicros(unsigned long value) { clockValue = value; }
