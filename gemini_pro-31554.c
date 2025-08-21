//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

// Define the traffic light states
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the traffic light timings (in seconds)
#define RED_TIME 10
#define YELLOW_TIME 3
#define GREEN_TIME 15

// Function to initialize the traffic light
void init_traffic_light(int *traffic_light) {
  *traffic_light = RED;
}

// Function to update the traffic light state
void update_traffic_light(int *traffic_light) {
  switch (*traffic_light) {
    case RED:
      *traffic_light = YELLOW;
      break;
    case YELLOW:
      *traffic_light = GREEN;
      break;
    case GREEN:
      *traffic_light = RED;
      break;
  }
}

// Function to run the traffic light simulation
void run_traffic_light_simulation(int *traffic_light, int duration) {
  // Initialize the simulation time
  int time = 0;

  // Run the simulation loop
  while (time < duration) {
    // Display the current traffic light state
    switch (*traffic_light) {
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

    // Update the traffic light state
    update_traffic_light(traffic_light);

    // Increment the simulation time
    time += 1;

    // Sleep for one second
    sleep(1);
  }
}

// Main function
int main() {
  // Initialize the traffic light
  int traffic_light;
  init_traffic_light(&traffic_light);

  // Run the traffic light simulation
  run_traffic_light_simulation(&traffic_light, 60);

  return 0;
}