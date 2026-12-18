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
