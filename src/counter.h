#pragma once
#include <Arduino.h>

class Counter {
  private:
    const uint16_t duration;          // Duration of the counter in milliseconds
    const uint16_t startValue;        // Starting value of the counter
    const uint16_t range;             // Range 0 to range-1 for the counter
    const uint16_t precent;           // Percentage value for the counter
    const bool prozentual;            // Flag to indicate if the counter should operate in percentage mode
    const uint16_t interval;          // Interval for each tick based on duration and range
    const uint16_t percentInterval;   // Interval for percentage-based updates
    uint16_t currentValue;            // Current value of the counter
    bool down;                        // Flag to indicate if the counter is forward or backward counting
  public:
      Counter(const uint16_t periode, const uint16_t start, const uint16_t bereich)
          : duration(periode), startValue(start), range(bereich), precent(0), prozentual(false),
            interval(duration / range), percentInterval(duration / 100), currentValue(startValue), down(false) {};
      Counter(const uint16_t periode, const uint16_t start, const uint16_t bereich, const uint16_t prozent)     
          : duration(periode), startValue(start), range(bereich), precent(prozent), prozentual(true),
            interval(duration / range), percentInterval(duration / 100), currentValue(startValue), down(false) {};
      void update();
      uint16_t getValue() const { return currentValue + startValue; }
};

void Counter::update() {
  static uint32_t nextTick = 0; // Next tick
  if (millis() >= nextTick) {
    nextTick += interval;
    uint16_t newValue = (currentValue + 1) % range; // Increment current value and wrap around using modulo
    if(!newValue) {
      down = !down; // Toggle the counting direction when wrapping around
    }
    switch (prozentual) {
      case true:
        if (!(newValue % percentInterval)) currentValue = newValue; // Increment current value and wrap around using modulo     
        break;
      case false:
        currentValue = (down) ? (range - 1 - newValue) : newValue;
        break;
    }
  }
}