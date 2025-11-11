#include <Adafruit_NeoPixel.h>

#define LED_PIN    6
#define LED_COUNT  30
#define BUTTON_PIN 2

Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

int currentPattern = 0;
unsigned long lastButtonPress = 0;

// Pattern data: {LED index, R, G, B}
const uint8_t pattern1[][4] = {
  {0, 255, 0, 0},
  {1, 255, 0, 0},
  {2, 255, 0, 0}
};

const uint8_t pattern2[][4] = {
  {0, 0, 255, 0},
  {1, 0, 255, 0},
  {2, 0, 255, 0},
  {3, 0, 255, 0}
};

const uint8_t pattern3[][4] = {
  {0, 0, 0, 255},
  {2, 255, 255, 255},
  {4, 255, 0, 255}
};

// Pattern sizes
const int patternSizes[] = {3, 4, 3};

// Store all patterns in a pointer array
const uint8_t* patterns[] = {
  (const uint8_t*)pattern1,
  (const uint8_t*)pattern2,
  (const uint8_t*)pattern3
};

void applyPattern(int patternIndex) {
  strip.clear();
  const uint8_t (*pattern)[4] = (const uint8_t (*)[4])patterns[patternIndex];
  int size = patternSizes[patternIndex];
  for (int i = 0; i < size; i++) {
    int led = pattern[i][0];
    int r = pattern[i][1];
    int g = pattern[i][2];
    int b = pattern[i][3];
    strip.setPixelColor(led, strip.Color(r, g, b));
  }
  strip.show();
}

void setup() {
  strip.begin();
  strip.show();
  pinMode(BUTTON_PIN, INPUT_PULLUP); // Button to GND
  applyPattern(currentPattern);
}

void loop() {
  if (digitalRead(BUTTON_PIN) == LOW && millis() - lastButtonPress > 300) {
    lastButtonPress = millis();
    currentPattern = (currentPattern + 1) % 3;
    applyPattern(currentPattern);
  }
}
