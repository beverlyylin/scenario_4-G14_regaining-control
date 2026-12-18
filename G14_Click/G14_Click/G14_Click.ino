// Arduino Leonardo | A0 = conditioned, full-wave rectified EMG (0 to VCC).
// Serial Monitor: 115200 baud. Send x to pause clicks, g to resume.
#include <Mouse.h>

const int threshold = 90;             // Example ADC count, adjust after observing A0.
const unsigned long clickMs = 80;    // Left button hold time.
const unsigned long resetMs = 100;   // Stay low this long to re-arm.

bool enabled = true;
bool ready = true;
bool pressed = false;
unsigned long pressedAt = 0;
unsigned long lastHigh = 0;
unsigned long lastPrint = 0;

void setup() {
  Serial.begin(115200);
  Mouse.begin();
}

void loop() {
  unsigned long now = millis();
  int adc = analogRead(A0);

  if (Serial.available()) {
    char key = Serial.read();
    if (key == 'x') enabled = false;
    if (key == 'g') enabled = true;
  }

  // Release even if the muscle stays active.
  if (pressed && (!enabled || now - pressedAt >= clickMs)) {
    Mouse.release(MOUSE_LEFT);
    pressed = false;
  }

  if (adc > threshold) {
    lastHigh = now;
    if (enabled && ready && !pressed) {
      Mouse.press(MOUSE_LEFT);
      pressedAt = now;
      pressed = true;
    }
    ready = false;
  } else if (now - lastHigh >= resetMs) {
    ready = true;
  }

  // Limit printing to 50 updates/s so sampling can run independently.
  if (now - lastPrint >= 20 && Serial.availableForWrite() >= 45) {
    lastPrint = now;
    Serial.print(F("ADC:"));
    Serial.print(adc);
    Serial.print(F(" Threshold:"));
    Serial.print(threshold);
    Serial.print(F(" Enabled:"));
    Serial.print(enabled);
    Serial.print(F(" Down:"));
    Serial.println(pressed);
  }
}
