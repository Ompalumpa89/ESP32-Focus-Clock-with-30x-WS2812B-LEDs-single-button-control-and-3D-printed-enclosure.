#include <Adafruit_NeoPixel.h>

#define LED_PIN 5
#define BUTTON_PIN 18
#define LED_COUNT 30

Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

// Timer settings
const unsigned long FOCUS_TIME = 25UL * 60UL * 1000UL;  // 25 minutes
const unsigned long BREAK_TIME = 5UL * 60UL * 1000UL;   // 5 minutes

const int BRIGHTNESS = 80;

// Button debounce
bool lastButtonState = HIGH;
bool buttonState = HIGH;
unsigned long buttonDownTime = 0;
unsigned long lastDebounceTime = 0;

const unsigned long debounceDelay = 40;
const unsigned long longPressTime = 1200;

enum Mode {
  STOPPED,
  FOCUS,
  BREAK,
  PAUSED,
  FINISHED
};

Mode mode = STOPPED;
Mode previousMode = FOCUS;

unsigned long modeStartTime = 0;
unsigned long pausedElapsed = 0;

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  strip.begin();
  strip.setBrightness(BRIGHTNESS);
  strip.clear();
  strip.show();

  startupAnimation();
}

void loop() {
  handleButton();

  if (mode == STOPPED) {
    idlePulse();
  }

  if (mode == FOCUS) {
    updateProgress(FOCUS_TIME, 255, 70, 0);

    if (millis() - modeStartTime >= FOCUS_TIME) {
      mode = BREAK;
      modeStartTime = millis();
      breakStartAnimation();
    }
  }

  if (mode == BREAK) {
    updateProgress(BREAK_TIME, 0, 100, 255);

    if (millis() - modeStartTime >= BREAK_TIME) {
      mode = FINISHED;
      finishedAnimation();
    }
  }

  if (mode == PAUSED) {
    pauseBlink();
  }

  if (mode == FINISHED) {
    finishedBlink();
  }
}

void shortPress() {
  if (mode == STOPPED || mode == FINISHED) {
    mode = FOCUS;
    previousMode = FOCUS;
    modeStartTime = millis();
    pausedElapsed = 0;
    startAnimation();
    return;
  }

  if (mode == FOCUS || mode == BREAK) {
    previousMode = mode;
    pausedElapsed = millis() - modeStartTime;
    mode = PAUSED;
    return;
  }

  if (mode == PAUSED) {
    mode = previousMode;
    modeStartTime = millis() - pausedElapsed;
    return;
  }
}

void resetClock() {
  mode = STOPPED;
  previousMode = FOCUS;
  pausedElapsed = 0;
  resetAnimation();
}

void handleButton() {
  bool reading = digitalRead(BUTTON_PIN);

  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading != buttonState) {
      buttonState = reading;

      if (buttonState == LOW) {
        buttonDownTime = millis();
      } else {
        unsigned long pressTime = millis() - buttonDownTime;

        if (pressTime >= longPressTime) {
          resetClock();
        } else {
          shortPress();
        }
      }
    }
  }

  lastButtonState = reading;
}

void updateProgress(unsigned long totalTime, int r, int g, int b) {
  unsigned long elapsed = millis() - modeStartTime;
  if (elapsed > totalTime) elapsed = totalTime;

  int leds = map(elapsed, 0, totalTime, 0, LED_COUNT);

  for (int i = 0; i < LED_COUNT; i++) {
    if (i < leds) {
      strip.setPixelColor(i, strip.Color(r, g, b));
    } else {
      strip.setPixelColor(i, strip.Color(3, 3, 3));
    }
  }

  strip.show();
}

void idlePulse() {
  static int val = 5;
  static int dir = 1;
  static unsigned long t = 0;

  if (millis() - t > 30) {
    t = millis();

    val += dir;
    if (val > 35) dir = -1;
    if (val < 5) dir = 1;

    for (int i = 0; i < LED_COUNT; i++) {
      strip.setPixelColor(i, strip.Color(val, val / 2, 0));
    }

    strip.show();
  }
}

void pauseBlink() {
  static bool on = false;
  static unsigned long t = 0;

  if (millis() - t > 500) {
    t = millis();
    on = !on;

    for (int i = 0; i < LED_COUNT; i++) {
      if (on) {
        strip.setPixelColor(i, strip.Color(70, 70, 0));
      } else {
        strip.setPixelColor(i, strip.Color(0, 0, 0));
      }
    }

    strip.show();
  }
}

void finishedBlink() {
  static bool on = false;
  static unsigned long t = 0;

  if (millis() - t > 300) {
    t = millis();
    on = !on;

    for (int i = 0; i < LED_COUNT; i++) {
      if (on) {
        strip.setPixelColor(i, strip.Color(0, 255, 50));
      } else {
        strip.setPixelColor(i, strip.Color(0, 0, 0));
      }
    }

    strip.show();
  }
}

void startupAnimation() {
  for (int i = 0; i < LED_COUNT; i++) {
    strip.setPixelColor(i, strip.Color(255, 80, 0));
    strip.show();
    delay(20);
  }

  delay(150);
  strip.clear();
  strip.show();
}

void startAnimation() {
  for (int r = 0; r < 2; r++) {
    for (int i = 0; i < LED_COUNT; i++) {
      strip.setPixelColor(i, strip.Color(255, 90, 0));
    }
    strip.show();
    delay(120);

    strip.clear();
    strip.show();
    delay(120);
  }
}

void breakStartAnimation() {
  for (int i = 0; i < LED_COUNT; i++) {
    strip.setPixelColor(i, strip.Color(0, 120, 255));
    strip.show();
    delay(20);
  }
}

void finishedAnimation() {
  for (int r = 0; r < 4; r++) {
    for (int i = 0; i < LED_COUNT; i++) {
      strip.setPixelColor(i, strip.Color(0, 255, 80));
    }
    strip.show();
    delay(150);

    strip.clear();
    strip.show();
    delay(150);
  }
}

void resetAnimation() {
  for (int i = LED_COUNT - 1; i >= 0; i--) {
    strip.setPixelColor(i, strip.Color(255, 0, 0));
    strip.show();
    delay(15);
  }

  delay(150);
  strip.clear();
  strip.show();
}
