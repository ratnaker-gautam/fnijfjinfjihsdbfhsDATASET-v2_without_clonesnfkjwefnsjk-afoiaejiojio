//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Traffic light states
#define RED 0
#define YELLOW 1
#define GREEN 2

// Traffic light durations (in seconds)
#define RED_DURATION 10
#define YELLOW_DURATION 5
#define GREEN_DURATION 15

// Probability of a car arriving during each second
#define CAR_ARRIVAL_PROBABILITY 0.1

// Main function
int main() {
  // Initialize random number generator
  srand(time(NULL));

  // Initialize traffic light state
  int state = RED;

  // Initialize time remaining in current state
  int time_remaining = RED_DURATION;

  // Main loop
  while (1) {
    // Decrement time remaining in current state
    time_remaining--;

    // Check if time remaining in current state is zero
    if (time_remaining == 0) {
      // Advance to the next state
      state = (state + 1) % 3;

      // Reset time remaining in current state
      switch (state) {
        case RED:
          time_remaining = RED_DURATION;
          break;
        case YELLOW:
          time_remaining = YELLOW_DURATION;
          break;
        case GREEN:
          time_remaining = GREEN_DURATION;
          break;
      }
    }

    // Check if a car arrives
    if (rand() / (RAND_MAX + 1.0) < CAR_ARRIVAL_PROBABILITY) {
      // Print a message indicating that a car has arrived
      printf("A car has arrived.\n");
    }

    // Sleep for one second
    sleep(1);
  }

  return 0;
}