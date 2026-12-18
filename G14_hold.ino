// Arduino Leonardo | Three active conditioned EMG inputs, ADC counts 0..1023.
// Use simulated signals or an approved isolated acquisition system.
// Serial 115200: g enables control, x releases the button and pauses.
// Keep this sketch in its own folder. Do not append old sketches.
#include <Mouse.h>

// A0 wrist up, A1 biceps, A2 triceps, A3 shrug, A4 wrist down.
const byte pins[5] = {A0, A1, A2, A3, A4};
const int clickThreshold = 150;
const int leftThreshold  = 45;
const int rightThreshold = 20;
const int upThreshold    = 90;
const int downThreshold  = 90;

const int dragThreshold = 15; // Only peaks in (15, 90] count toward a hold
const unsigned long holdMs = 600; // toggle drag once per sustained contraction
static_assert(dragThreshold < clickThreshold, "Set drag below click");
const unsigned long resetMs = 100;  // quiet time before a new gesture
const unsigned long clickMs = 80;
const unsigned long windowMs = 10;
const int moveStep = 5;
const int requiredWindows = 2; // reject isolated A0 spikes

int peak[5] = {};
bool enabled = false;
bool dragging = false;
bool clicking = false;
bool timingHold = false;
bool armed = false;
int highCount = 0;
unsigned long holdAt = 0, clickAt = 0, lastHigh = 0, windowAt = 0;

void setup() {
  Serial.begin(115200);
  Mouse.begin();
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);
  windowAt = millis();
}

void setControl(bool run) {
  Mouse.release(MOUSE_LEFT);
  digitalWrite(LED_BUILTIN, LOW);
  enabled = run;
  dragging = clicking = timingHold = armed = false;
  highCount = 0;
  lastHigh = windowAt = millis();
  for (int i = 0; i < 5; ++i) peak[i] = 0;
}

void startClick(unsigned long now) {
  Mouse.press(MOUSE_LEFT);
  clicking = true;
  clickAt = now;
}
void updateButton(unsigned long now) {
  if (clicking && now - clickAt >= clickMs) {
    Mouse.release(MOUSE_LEFT);
    clicking = false;
  }
  // Each peak represents one 10 ms window. A low window breaks the hold.
  if (peak[0] <= dragThreshold) {
    timingHold = false;
    highCount = 0;
    if (now - lastHigh >= resetMs) {
      armed = true;
    }
    return;
  }
  lastHigh = now;
  if (!armed) return;
  // Above 90: break the hold even at its deadline. Never click while locked.
  if (peak[0] > clickThreshold) {
    timingHold = false;
    if (!dragging && ++highCount >= requiredWindows) {
      startClick(now);
      armed = false; // ignore the entire tail until 100 ms of rest
      highCount = 0;
    }
    return;
  }

  // Only the middle band can start or finish a drag toggle.
  highCount = 0;
  if (!timingHold) {
    timingHold = true;
    holdAt = now;
  }
  if (now - holdAt >= holdMs) {
    dragging = !dragging;
    if (dragging) Mouse.press(MOUSE_LEFT);
    else Mouse.release(MOUSE_LEFT);
    digitalWrite(LED_BUILTIN, dragging ? HIGH : LOW);
    armed = false;
    timingHold = false;
  }
}

// Opposing signals cancel on their own axis. Diagonals are allowed.
int axisStep(bool negative, bool positive) {
  if (negative == positive) return 0;
  return negative ? -moveStep : moveStep;
}

void loop() {
  while (Serial.available() > 0) {
    char key = Serial.read();
    if (key == 'x') setControl(false);
    if (key == 'g' && !enabled) setControl(true);
  }
  for (int i = 0; i < 3; ++i) { // A3 and A4 disconnected
    int sample = analogRead(pins[i]);
    if (sample > peak[i]) peak[i] = sample;
  }
  unsigned long now = millis();
  if (now - windowAt < windowMs) return;
  windowAt = now;

  if (enabled) {
    updateButton(now);
    int dx = axisStep(peak[1] > leftThreshold, peak[2] > rightThreshold);
    int dy = 0;
    // Prevent the 80 ms ordinary click from accidentally dragging.
    if (!clicking && (dx || dy)) Mouse.move(dx, dy, 0);
  }

  // C L R U D = peaks, E = enabled, Drag = locked, Arm = A0 ready.
  if (Serial.availableForWrite() >= 56) {
    Serial.print(F("C:")); Serial.print(peak[0]);
    Serial.print(F(" L:")); Serial.print(peak[1]);
    Serial.print(F(" R:")); Serial.print(peak[2]);
    Serial.print(F(" U:")); Serial.print(peak[3]);
    Serial.print(F(" D:")); Serial.print(peak[4]);
    Serial.print(F(" E:")); Serial.print(enabled);
    Serial.print(F(" Drag:")); Serial.print(dragging);
    Serial.print(F(" Arm:")); Serial.print(armed);
    Serial.print(F(" H:")); Serial.print(dragThreshold);
    Serial.print(F(" T:")); Serial.println(clickThreshold);
  }
  for (int i = 0; i < 5; ++i) peak[i] = 0;
}
