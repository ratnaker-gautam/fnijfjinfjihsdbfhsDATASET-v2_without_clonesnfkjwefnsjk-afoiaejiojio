//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

// Define the traffic light states
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the number of states
#define NUM_STATES 3

// Define the time (in seconds) for each state
#define RED_TIME 10
#define YELLOW_TIME 5
#define GREEN_TIME 15

// Create a function to simulate the traffic light
void simulate_traffic_light() {
  // Initialize the current state to RED
  int current_state = RED;

  // Set the timer for the current state
  int timer = RED_TIME;

  // Loop until the user exits the program
  while (1) {
    // Decrement the timer
    timer--;

    // If the timer reaches 0, advance to the next state
    if (timer == 0) {
      current_state = (current_state + 1) % NUM_STATES;

      // Set the timer for the new state
      switch (current_state) {
        case RED:
          timer = RED_TIME;
          break;
        case YELLOW:
          timer = YELLOW_TIME;
          break;
        case GREEN:
          timer = GREEN_TIME;
          break;
      }
    }

    // Display the current state of the traffic light
    printf("Current state: ");
    switch (current_state) {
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
  }
}

// Main function
int main() {
  // Simulate the traffic light
  simulate_traffic_light();

  return 0;
}