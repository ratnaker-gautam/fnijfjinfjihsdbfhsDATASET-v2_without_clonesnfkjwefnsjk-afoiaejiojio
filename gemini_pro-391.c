//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

// Define the states of the traffic light
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the duration of each state (in seconds)
#define RED_DURATION 30
#define YELLOW_DURATION 5
#define GREEN_DURATION 45

// Define the number of cars in each lane
#define NUM_CARS_NORTH 10
#define NUM_CARS_EAST 15
#define NUM_CARS_SOUTH 20
#define NUM_CARS_WEST 25

// Define the initial state of the traffic light
int state = RED;

int main() {
  // Initialize the simulation time
  int time = 0;

  // Main simulation loop
  while (time < 1000) {
    // Update the state of the traffic light
    switch (state) {
      case RED:
        if (time % RED_DURATION == 0) {
          state = YELLOW;
        }
        break;
      case YELLOW:
        if (time % YELLOW_DURATION == 0) {
          state = GREEN;
        }
        break;
      case GREEN:
        if (time % GREEN_DURATION == 0) {
          state = RED;
        }
        break;
    }

    // Update the number of cars in each lane
    int num_cars_north = NUM_CARS_NORTH;
    int num_cars_east = NUM_CARS_EAST;
    int num_cars_south = NUM_CARS_SOUTH;
    int num_cars_west = NUM_CARS_WEST;

    // Let the cars in the green lane pass
    switch (state) {
      case GREEN:
        if (num_cars_north > 0) {
          num_cars_north--;
        }
        if (num_cars_east > 0) {
          num_cars_east--;
        }
        if (num_cars_south > 0) {
          num_cars_south--;
        }
        if (num_cars_west > 0) {
          num_cars_west--;
        }
        break;
    }

    // Print the state of the traffic light and the number of cars in each lane
    printf("State: %s\n", state == RED ? "RED" : state == YELLOW ? "YELLOW" : "GREEN");
    printf("Number of cars in each lane:\n");
    printf("  North: %d\n", num_cars_north);
    printf("  East: %d\n", num_cars_east);
    printf("  South: %d\n", num_cars_south);
    printf("  West: %d\n", num_cars_west);

    // Increment the simulation time
    time++;
  }

  return 0;
}