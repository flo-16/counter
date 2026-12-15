//#include <Arduino.h>
#include "counter.h"

//Counter counter(4000, 0, 256); // Create a counter with a period of 4000 ms, starting at 0, with a range of 256
Counter counter(4000, 0, 256, 5); // Create a counter with a period of 4000 ms, starting at 0, with a range of 256 and a percentage of 5

void setup() {
}

void loop() {
  counter.update(); // Update the counter
  uint16_t value = counter.getValue(); // Get the current value of the counter
  delay(2); // Delay to avoid overwhelming the CPU
}
