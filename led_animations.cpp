#include <FastLED.h>
#include "led_animations.h"
#include "config.h"

CRGB leds[NUM_LEDS];

void setupLeds() {
  FastLED.addLeds<WS2812B, LED_PIN, GRB>(leds, NUM_LEDS);
  FastLED.setBrightness(100);
}

void updateLedAnimations() {
  // TODO: Tulis logika untuk bar RPM dan animasi lainnya
}