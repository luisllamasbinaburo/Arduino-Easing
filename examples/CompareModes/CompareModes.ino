// Compare the three cubic directions on a one-second transition.
// Open Serial Plotter at 115200 baud. Board + USB only.
#include <EasingLib.h>

Easing easeIn(EASE_IN_CUBIC, 1000);
Easing easeOut(EASE_OUT_CUBIC, 1000);
Easing easeInOut(EASE_IN_OUT_CUBIC, 1000);
unsigned long cycleStart = 0;

void setup() {
  Serial.begin(115200);
  cycleStart = millis() - 1500UL; // Start the first cycle immediately.
}

void loop() {
  const unsigned long now = millis();
  if (now - cycleStart >= 1500UL) {
    cycleStart = now;
    easeIn.Init(0);
    easeOut.Init(0);
    easeInOut.Init(0);
    easeIn = 100;
    easeOut = 100;
    easeInOut = 100;
  }
  Serial.print("In:");
  Serial.print(easeIn.GetValue());
  Serial.print("\tOut:");
  Serial.print(easeOut.GetValue());
  Serial.print("\tInOut:");
  Serial.println(easeInOut.GetValue());
  delay(10);
}
