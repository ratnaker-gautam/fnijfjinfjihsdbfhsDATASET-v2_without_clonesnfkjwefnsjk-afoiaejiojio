//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 10
#define MAX_PASSENGERS 5

typedef struct Passenger {
  char name[20];
  int floor;
  int destination;
} Passenger;

void simulate_elevator(Passenger passengers[]) {
  int current_floor = 1;
  int destination_floor;
  int num_passengers = 0;

  // Initialize passengers
  for (int i = 0; i < MAX_PASSENGERS; i++) {
    passengers[i].name[0] = '\0';
    passengers[i].floor = -1;
    passengers[i].destination = -1;
  }

  // Start the elevator simulation
  while (num_passengers > 0) {
    // Get the destination floor of the next passenger
    destination_floor = rand() % MAX_FLOORS + 1;

    // Check if the passenger has already reached their destination
    for (int i = 0; i < num_passengers; i++) {
      if (passengers[i].floor == destination_floor) {
        passengers[i].floor = MAX_FLOORS;
        num_passengers--;
      }
    }

    // Move the elevator to the destination floor
    current_floor = destination_floor;

    // Print the current floor
    printf("Current floor: %d\n", current_floor);

    // Sleep for a random amount of time
    sleep(rand() % 5);
  }

  // End of the simulation
  printf("The elevator has reached the top floor.\n");
}

int main() {
  Passenger passengers[MAX_PASSENGERS];

  // Simulate the elevator
  simulate_elevator(passengers);

  return 0;
}