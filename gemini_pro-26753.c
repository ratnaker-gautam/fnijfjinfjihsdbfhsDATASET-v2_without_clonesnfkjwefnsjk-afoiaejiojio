//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

// Define the traffic light states
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the duration of each traffic light state (in seconds)
#define RED_DURATION 15
#define YELLOW_DURATION 5
#define GREEN_DURATION 20

// Define the traffic light colors
#define RED_COLOR "\x1B[31m"
#define YELLOW_COLOR "\x1B[33m"
#define GREEN_COLOR "\x1B[32m"
#define RESET_COLOR "\x1B[0m"

// Function to display the current traffic light state
void display_traffic_light(int state) {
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
}

// Function to simulate the traffic light controller
void traffic_light_controller() {
  // Initialize the traffic light state
  int state = RED;

  // Create a loop to simulate the traffic light controller
  while (1) {
    // Display the current traffic light state
    display_traffic_light(state);

    // Wait for the specified duration
    switch (state) {
      case RED:
        sleep(RED_DURATION);
        break;
      case YELLOW:
        sleep(YELLOW_DURATION);
        break;
      case GREEN:
        sleep(GREEN_DURATION);
        break;
    }

    // Change the traffic light state
    state = (state + 1) % 3;
  }
}

// Main function
int main() {
  // Simulate the traffic light controller
  traffic_light_controller();

  return 0;
}