//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 5
#define NUM_PASSENGERS 3

typedef struct Passenger {
  char name[20];
  int floor;
  int destination;
} Passenger;

void simulate_elevator(Passenger *passengers) {
  int currentFloor = 1;
  int targetFloor;
  time_t timer = time(NULL);

  // Randomly select a target floor for each passenger
  for (int i = 0; i < NUM_PASSENGERS; i++) {
    passengers[i].destination = rand() % NUM_FLOORS;
  }

  // Wait for the elevator to reach the target floor
  while (currentFloor != passengers[0].destination) {
    // Update the current floor
    currentFloor = rand() % NUM_FLOORS;

    // Simulate time spent on the floor
    sleep(1);

    // Print the current floor
    printf("Current floor: %d\n", currentFloor);
  }

  // Announce arrival at the target floor
  printf("Arrival at floor: %d\n", passengers[0].destination);

  // Simulate passengers exiting the elevator
  sleep(2);
}

int main() {
  Passenger passengers[NUM_PASSENGERS];

  // Initialize passengers
  for (int i = 0; i < NUM_PASSENGERS; i++) {
    passengers[i].name[0] = 'A' + i;
    passengers[i].floor = rand() % NUM_FLOORS;
  }

  // Simulate the elevator
  simulate_elevator(passengers);

  return 0;
}