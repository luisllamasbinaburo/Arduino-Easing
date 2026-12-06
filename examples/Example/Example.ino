/***************************************************
Copyright (c) 2019 Luis Llamas
(www.luisllamas.es)
Licensed under the Apache License, Version 2.0 (the "License"); you may not use this file except in compliance with the License. You may obtain a copy of the License at http://www.apache.org/licenses/LICENSE-2.0
Unless required by applicable law or agreed to in writing, software distributed under the License is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied. See the License for the specific language governing permissions and limitations under the License
 ****************************************************/

 #include "EasingLib.h"

// Open Serial Plotter at 115200 baud. Board + USB only.
const float targets[] = {0, 1000, 4000, 2000, 1000, 3000, 5000, 1000};
Easing easing; // Default: cubic IN-OUT, 1000 ms. No parentheses here.
unsigned long lastTargetTime = 0;
unsigned int targetIndex = 0;

void setup() {
  Serial.begin(115200);
  easing.Init(targets[0]);
  lastTargetTime = millis();
}

void loop() {
  const unsigned long now = millis();
  if (now - lastTargetTime >= 1500UL) {
    lastTargetTime = now;
    targetIndex = (targetIndex + 1) % (sizeof(targets) / sizeof(targets[0]));
    easing = targets[targetIndex];
  }
  Serial.print("Target:");
  Serial.print(easing.GetSetpoint());
  Serial.print('\t');
  Serial.print("Value:");
  Serial.println(easing.GetValue());
  delay(10); // Only limits serial output; easing itself does not block.
}
