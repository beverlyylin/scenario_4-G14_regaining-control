// Arduino Leonardo: A0 click, A1 left, A2 right. Use conditioned 0..VCC inputs.
// Serial Monitor 115200: x pauses all mouse actions, g resumes.
#include <Mouse.h>

const int clickThreshold = 90;  // A0
const int leftThreshold  = 45;  // A1: adjust separately
const int rightThreshold = 15;  // A2: adjust separately
const int clickBaseline = 0;    // Zero means compare raw ADC counts directly.
const int leftBaseline  = 0;
const int rightBaseline = 0;

const unsigned long clickMs = 80;
const unsigned long resetMs = 100;
const unsigned long moveMs = 10;
const int moveStep = 3;         // Relative mouse units per movement update

bool enabled = true;
bool ready = true;
bool pressed = false;
unsigned long pressedAt = 0;
unsigned long lastHigh = 0;
unsigned long lastMove = 0;
unsigned long lastPrint = 0;
int leftPeak = 0;
int rightPeak = 0;

void setup() {
  Serial.begin(115200);
  Mouse.begin();
}

void loop() {
  unsigned long now = millis();
  int clickADC = analogRead(A0);
  int leftADC = analogRead(A1);
  int rightADC = analogRead(A2);

  if (Serial.available()) {
    char key = Serial.read();
    if (key == 'x') enabled = false;
    if (key == 'g') enabled = true;
  }

  // A0: one click per contraction. Always release after 80 ms.
  if (pressed && (!enabled || now - pressedAt >= clickMs)) {
    Mouse.release(MOUSE_LEFT);
    pressed = false;
  }

  bool clickHigh = clickADC > clickBaseline + clickThreshold;
  if (clickHigh) {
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

  // A1/A2: track the peaks in each 10 ms window to bridge rectifier zero crossings.
  // Discard movement during a click or pause so the mouse cannot drag.
  if (!enabled || pressed || clickHigh) {
    leftPeak = 0;
    rightPeak = 0;
    lastMove = now;
  } else {
    leftPeak = max(leftPeak, leftADC);
    rightPeak = max(rightPeak, rightADC);
    if (now - lastMove >= moveMs) {
      bool left = leftPeak > leftBaseline + leftThreshold;
      bool right = rightPeak > rightBaseline + rightThreshold;
      if (left && !right) Mouse.move(-moveStep, 0, 0);
      if (right && !left) Mouse.move(moveStep, 0, 0);
      lastMove = now;
      leftPeak = 0;
      rightPeak = 0;
    }
  }

  // Plot raw ADC counts about 50 times per second, including while paused.
  if (now - lastPrint >= 20 && Serial.availableForWrite() >= 55) {
    lastPrint = now;
    Serial.print(F("Click:"));
    Serial.print(clickADC);
    Serial.print(F(" Left:"));
    Serial.print(leftADC);
    Serial.print(F(" Right:"));
    Serial.print(rightADC);
    Serial.print(F(" Enabled:"));
    Serial.print(enabled);
    Serial.print(F(" Down:"));
    Serial.println(pressed);
  }
}
