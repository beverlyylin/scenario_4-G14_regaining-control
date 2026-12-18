// Arduino Leonardo | Group 14 EMG Mouse
// Three active EMG channels.
// A0: Wrist extension - Click, hold and drag.
// A1: Biceps - Move left.
// A2: Triceps - Move right.
// Serial Monitor: 115200 baud.
// Send 'g' to enable control and 'x' to release and pause.
// Use simulated signals or an approved isolated acquisition system.

#include <Mouse.h>

// Analogue input channels
const byte pins[3] = {A0, A1, A2};

// EMG activation thresholds (ADC counts)
const int clickThreshold = 150;
const int dragThreshold  = 15;
const int leftThreshold  = 45;
const int rightThreshold = 20;

// Timing and movement parameters
const unsigned long holdMs = 600;
const unsigned long resetMs = 100;
const unsigned long clickMs = 80;
const unsigned long windowMs = 10;

const int moveStep = 5;
const int requiredWindows = 2;

static_assert(dragThreshold < clickThreshold,
              "Set drag threshold below click threshold");

// Peak values for the three EMG channels
int peak[3] = {};

// System state variables
bool enabled = false;
bool dragging = false;
bool clicking = false;
bool timingHold = false;
bool armed = false;

int highCount = 0;

// Timing variables
unsigned long holdAt = 0;
unsigned long clickAt = 0;
unsigned long lastHigh = 0;
unsigned long windowAt = 0;

void clearPeaks() {
  for (byte i = 0; i < 3; ++i) {
    peak[i] = 0;
  }
}

void setup() {
  Serial.begin(115200);
  Mouse.begin();

  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);

  windowAt = millis();
}

// Enable or disable mouse control
void setControl(bool run) {
  Mouse.release(MOUSE_LEFT);
  digitalWrite(LED_BUILTIN, LOW);

  enabled = run;
  dragging = false;
  clicking = false;
  timingHold = false;
  armed = false;

  highCount = 0;
  lastHigh = windowAt = millis();

  clearPeaks();
}

// Process click, hold and drag gestures
void updateButton(unsigned long now) {

  // Automatically release a normal click after 80 ms
  if (clicking && now - clickAt >= clickMs) {
    Mouse.release(MOUSE_LEFT);
    clicking = false;
  }

  // Resting state: ADC value at or below 15
  // Require 100 ms of rest before accepting another gesture
  if (peak[0] <= dragThreshold) {
    timingHold = false;
    highCount = 0;

    if (now - lastHigh >= resetMs) {
      armed = true;
    }

    return;
  }

  lastHigh = now;

  // Prevent repeated activation during sustained contraction
  if (!armed) return;

  // Strong contraction: ADC value above 150
  // Require two consecutive high windows to reject isolated spikes
  if (peak[0] > clickThreshold) {
    timingHold = false;

    if (!dragging && ++highCount >= requiredWindows) {
      Mouse.press(MOUSE_LEFT);

      clicking = true;
      clickAt = now;
      armed = false;
      highCount = 0;
    }

    return;
  }

  // Moderate contraction: ADC value between 16 and 150
  // Maintain activation for 600 ms to toggle drag mode
  highCount = 0;

  if (!timingHold) {
    timingHold = true;
    holdAt = now;
  }

  if (now - holdAt >= holdMs) {
    dragging = !dragging;

    if (dragging) {
      Mouse.press(MOUSE_LEFT);
    } else {
      Mouse.release(MOUSE_LEFT);
    }

    // LED indicates whether drag mode is active
    digitalWrite(LED_BUILTIN, dragging ? HIGH : LOW);

    armed = false;
    timingHold = false;
  }
}

// Control horizontal cursor movement
void updateMovement() {
  bool left = peak[1] > leftThreshold;
  bool right = peak[2] > rightThreshold;

  // Prevent movement during an ordinary click
  // Cancel movement if both channels are active or inactive
  if (clicking || left == right) return;

  Mouse.move(left ? -moveStep : moveStep, 0, 0);
}

// Display EMG readings and system status
void reportStatus() {
  if (Serial.availableForWrite() < 56) return;

  Serial.print(F("C:"));
  Serial.print(peak[0]);

  Serial.print(F(" L:"));
  Serial.print(peak[1]);

  Serial.print(F(" R:"));
  Serial.print(peak[2]);

  // Unused vertical channels retained for serial compatibility
  Serial.print(F(" U:0 D:0 E:"));
  Serial.print(enabled);

  Serial.print(F(" Drag:"));
  Serial.print(dragging);

  Serial.print(F(" Arm:"));
  Serial.print(armed);

  Serial.print(F(" H:"));
  Serial.print(dragThreshold);

  Serial.print(F(" T:"));
  Serial.println(clickThreshold);
}

void loop() {

  // Read serial commands
  while (Serial.available() > 0) {
    char key = Serial.read();

    if (key == 'x') {
      setControl(false);
    }

    if (key == 'g' && !enabled) {
      setControl(true);
    }
  }

  // Sample all three EMG channels
  // Store the maximum ADC value within each 10 ms window
  for (byte i = 0; i < 3; ++i) {
    int sample = analogRead(pins[i]);

    if (sample > peak[i]) {
      peak[i] = sample;
    }
  }

  unsigned long now = millis();

  // Process signals every 10 ms
  if (now - windowAt < windowMs) return;

  windowAt = now;

  if (enabled) {
    updateButton(now);
    updateMovement();
  }

  // Report readings and reset peak values
  reportStatus();
  clearPeaks();
}
