// Change targets every 600 ms, before each 1000 ms transition finishes.
// Open Serial Plotter at 115200 baud. No extra hardware is required.
#include <EasingLib.h>

Easing easing(EASE_IN_OUT_CUBIC, 1000);
unsigned long lastTargetTime = 0;
bool highTarget = true;

void setup() {
  Serial.begin(115200);
  easing = 100;
  lastTargetTime = millis();
}

void loop() {
  const unsigned long now = millis();
  if (now - lastTargetTime >= 600UL) {
    lastTargetTime = now;
    highTarget = !highTarget;
    easing = highTarget ? 100.0f : 20.0f;
  }
  Serial.print("Target:");
  Serial.print(easing.GetSetpoint());
  Serial.print('\t');
  Serial.print("Value:");
  Serial.println(static_cast<float>(easing)); // Conversion calls GetValue().
  delay(10);
}
