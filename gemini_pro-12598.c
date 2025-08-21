//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Define the traffic light states
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the traffic light colors
#define RED_COLOR "\033[31m"
#define YELLOW_COLOR "\033[33m"
#define GREEN_COLOR "\033[32m"
#define RESET_COLOR "\033[0m"

// Define the traffic light timing
#define RED_TIME 5
#define YELLOW_TIME 1
#define GREEN_TIME 5

// Main function
int main() {
  // Get the current time
  time_t now = time(NULL);

  // Initialize the traffic light state
  int state = RED;

  // Main loop
  while (1) {
    // Get the current time
    time_t now = time(NULL);

    // Check the current state
    if (state == RED) {
      // Print the red light
      printf("%sRED%s\n", RED_COLOR, RESET_COLOR);

      // Wait for the red light time
      sleep(RED_TIME);

      // Change the state to yellow
      state = YELLOW;
    } else if (state == YELLOW) {
      // Print the yellow light
      printf("%sYELLOW%s\n", YELLOW_COLOR, RESET_COLOR);

      // Wait for the yellow light time
      sleep(YELLOW_TIME);

      // Change the state to green
      state = GREEN;
    } else if (state == GREEN) {
      // Print the green light
      printf("%sGREEN%s\n", GREEN_COLOR, RESET_COLOR);

      // Wait for the green light time
      sleep(GREEN_TIME);

      // Change the state to red
      state = RED;
    }
  }

  return 0;
}