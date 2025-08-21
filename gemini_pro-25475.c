//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the states of the traffic light
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the time (in seconds) that each state will last
#define RED_TIME 10
#define YELLOW_TIME 3
#define GREEN_TIME 15

// Create a function to control the traffic light
void control_traffic_light(int time, int state) {
  // Print the current state of the traffic light
  switch (state) {
    case RED:
      printf("Red light is on\n");
      break;
    case YELLOW:
      printf("Yellow light is on\n");
      break;
    case GREEN:
      printf("Green light is on\n");
      break;
  }

  // Wait for the specified time
  sleep(time);

  // Change the state of the traffic light
  state = (state + 1) % 3;

  // Recursively call the control_traffic_light function
  control_traffic_light(time, state);
}

// Create a main function
int main() {
  // Set the random seed
  srand(time(NULL));

  // Choose a random state for the traffic light
  int state = rand() % 3;

  // Control the traffic light
  control_traffic_light(0, state);

  return 0;
}