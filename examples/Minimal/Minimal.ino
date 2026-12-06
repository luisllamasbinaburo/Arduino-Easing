// One transition from zero to 100. Open Serial Plotter at 115200 baud.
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
