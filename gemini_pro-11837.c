//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define GREEN 1
#define YELLOW 2
#define RED 3

int main() {
  // Set up the traffic light states
  int state = GREEN;
  int timer = 30; // 30 seconds per state

  // Main loop to control the traffic light
  while (1) {
    // Display the current state of the traffic light
    printf("Current state: ");
    switch (state) {
      case GREEN:
        printf("GREEN\n");
        break;
      case YELLOW:
        printf("YELLOW\n");
        break;
      case RED:
        printf("RED\n");
        break;
    }

    // Decrement the timer for the current state
    timer--;

    // Check if the timer has expired for the current state
    if (timer <= 0) {
      // Advance to the next state
      switch (state) {
        case GREEN:
          state = YELLOW;
          timer = 5; // 5 seconds for yellow
          break;
        case YELLOW:
          state = RED;
          timer = 30; // 30 seconds for red
          break;
        case RED:
          state = GREEN;
          timer = 30; // 30 seconds for green
          break;
      }
    }

    // Sleep for 1 second
    sleep(1);
  }

  return 0;
}