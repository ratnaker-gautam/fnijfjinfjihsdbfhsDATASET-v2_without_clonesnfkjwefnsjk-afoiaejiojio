//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the states of the traffic light
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the duration of each state in seconds
#define RED_DURATION 10
#define YELLOW_DURATION 3
#define GREEN_DURATION 15

// Function to simulate the traffic light controller
void trafficLightController() {
  // Initialize the state of the traffic light to RED
  int state = RED;

  // Initialize the timer to 0
  int timer = 0;

  // Loop forever
  while (1) {
    // Increment the timer
    timer++;

    // Check if the timer has reached the duration of the current state
    if (timer == RED_DURATION && state == RED) {
      // Change the state to YELLOW
      state = YELLOW;

      // Reset the timer
      timer = 0;
    } else if (timer == YELLOW_DURATION && state == YELLOW) {
      // Change the state to GREEN
      state = GREEN;

      // Reset the timer
      timer = 0;
    } else if (timer == GREEN_DURATION && state == GREEN) {
      // Change the state to RED
      state = RED;

      // Reset the timer
      timer = 0;
    }

    // Print the state of the traffic light
    printf("The traffic light is %s\n", state == RED ? "RED" : state == YELLOW ? "YELLOW" : "GREEN");

    // Sleep for 1 second
    sleep(1);
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Simulate the traffic light controller
  trafficLightController();

  return 0;
}