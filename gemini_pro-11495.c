//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Define the traffic light states
#define RED 0
#define GREEN 1
#define YELLOW 2

// Define the traffic light durations
#define RED_DURATION 10
#define GREEN_DURATION 15
#define YELLOW_DURATION 5

// Define the traffic light colors
#define RED_COLOR "\033[31m"
#define GREEN_COLOR "\033[32m"
#define YELLOW_COLOR "\033[33m"
#define RESET_COLOR "\033[0m"

// Main function
int main() {
  // Initialize the traffic light state
  int state = RED;

  // Main loop
  while (1) {
    // Print the current traffic light state
    switch (state) {
      case RED:
        printf(RED_COLOR "RED" RESET_COLOR);
        break;
      case GREEN:
        printf(GREEN_COLOR "GREEN" RESET_COLOR);
        break;
      case YELLOW:
        printf(YELLOW_COLOR "YELLOW" RESET_COLOR);
        break;
    }

    // Sleep for the appropriate duration
    switch (state) {
      case RED:
        sleep(RED_DURATION);
        break;
      case GREEN:
        sleep(GREEN_DURATION);
        break;
      case YELLOW:
        sleep(YELLOW_DURATION);
        break;
    }

    // Advance the traffic light state
    state = (state + 1) % 3;
  }

  return 0;
}