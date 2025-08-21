//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the states of the traffic light
#define RED      0
#define YELLOW   1
#define GREEN    2

// Define the duration of each state (in seconds)
#define RED_DURATION   10
#define YELLOW_DURATION    5
#define GREEN_DURATION    20

// Define the state of the traffic light
int state = RED;

// Define the time that the traffic light has been in its current state
int time_in_state = 0;

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Main loop
  while (1) {
    // Update the time that the traffic light has been in its current state
    time_in_state++;

    // Change the state of the traffic light if necessary
    switch (state) {
      case RED:
        if (time_in_state >= RED_DURATION) {
          state = YELLOW;
          time_in_state = 0;
        }
        break;
      case YELLOW:
        if (time_in_state >= YELLOW_DURATION) {
          state = GREEN;
          time_in_state = 0;
        }
        break;
      case GREEN:
        if (time_in_state >= GREEN_DURATION) {
          state = RED;
          time_in_state = 0;
        }
        break;
    }

    // Print the state of the traffic light
    printf("State: ");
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

    // Delay for one second
    sleep(1);
  }

  return 0;
}