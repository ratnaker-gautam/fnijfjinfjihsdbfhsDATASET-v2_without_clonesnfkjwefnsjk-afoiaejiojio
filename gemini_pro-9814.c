//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Traffic light states
#define RED 0
#define YELLOW 1
#define GREEN 2

// Traffic light probabilities
#define P_RED 0.5
#define P_YELLOW 0.25
#define P_GREEN 0.25

// Traffic light durations
#define RED_DURATION 10
#define YELLOW_DURATION 5
#define GREEN_DURATION 15

// Main function
int main() {
  // Initialize random number generator
  srand(time(NULL));

  // Current traffic light state
  int state = RED;

  // Current traffic light duration
  int duration = RED_DURATION;

  // Main loop
  while (1) {
    // Decrement traffic light duration
    duration--;

    // Check if traffic light duration has expired
    if (duration <= 0) {
      // Change traffic light state
      state = (state + 1) % 3;

      // Reset traffic light duration
      switch (state) {
        case RED:
          duration = RED_DURATION;
          break;
        case YELLOW:
          duration = YELLOW_DURATION;
          break;
        case GREEN:
          duration = GREEN_DURATION;
          break;
      }
    }

    // Print traffic light state
    switch (state) {
      case RED:
        printf("RED\n");
        break;
      case YELLOW:
        printf("YELLOW\n");
        break;
      case GREEN:
        printf("GREEN\n");
        break;
    }

    // Sleep for 1 second
    sleep(1);
  }

  return 0;
}