//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Define the traffic light states
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the traffic light timing
#define RED_TIME 5
#define YELLOW_TIME 2
#define GREEN_TIME 5

// Define the traffic light colors
#define RED_COLOR "\e[31m"
#define YELLOW_COLOR "\e[33m"
#define GREEN_COLOR "\e[32m"
#define RESET_COLOR "\e[0m"

// Define the traffic light pattern
int traffic_light_pattern[] = {RED, YELLOW, GREEN};

// Main function
int main() {
  // Initialize the traffic light state
  int state = RED;

  // Loop forever
  while (1) {
    // Print the traffic light color
    switch (state) {
      case RED:
        printf(RED_COLOR "RED" RESET_COLOR);
        break;
      case YELLOW:
        printf(YELLOW_COLOR "YELLOW" RESET_COLOR);
        break;
      case GREEN:
        printf(GREEN_COLOR "GREEN" RESET_COLOR);
        break;
    }

    // Sleep for the appropriate amount of time
    switch (state) {
      case RED:
        sleep(RED_TIME);
        break;
      case YELLOW:
        sleep(YELLOW_TIME);
        break;
      case GREEN:
        sleep(GREEN_TIME);
        break;
    }

    // Update the traffic light state
    state = traffic_light_pattern[(state + 1) % 3];
  }

  return 0;
}