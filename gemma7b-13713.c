//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: expert-level
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 10
#define MAX_PASSENGERS 5

typedef struct Passenger {
  char name[20];
  int floor;
  int destination;
} Passenger;

void simulate_elevator(Passenger passengers[], int num_passengers) {
  int current_floor = 1;
  int target_floor;
  int passengers_on = num_passengers;

  // Randomly select a target floor for each passenger
  for (int i = 0; i < num_passengers; i++) {
    passengers[i].destination = rand() % MAX_FLOORS + 1;
  }

  // Move the elevator to the highest floor first
  target_floor = passengers[0].destination;
  while (current_floor < target_floor) {
    current_floor++;
    printf("The elevator is moving up to floor %d.\n", current_floor);
    sleep(1);
  }

  // Pick up passengers and move to their respective floors
  for (int i = 0; i < num_passengers; i++) {
    if (current_floor == passengers[i].floor) {
      passengers_on--;
      printf("%s has entered the elevator.\n", passengers[i].name);
      target_floor = passengers[i].destination;
      current_floor = passengers[i].destination;
      printf("The elevator is moving to floor %d.\n", current_floor);
      sleep(1);
    }
  }

  // Move the elevator to the ground floor
  while (current_floor > 1) {
    current_floor--;
    printf("The elevator is moving down to floor %d.\n", current_floor);
    sleep(1);
  }

  // All passengers have exited the elevator
  printf("All passengers have exited the elevator.\n");
}

int main() {
  // Create an array of passengers
  Passenger passengers[MAX_PASSENGERS];

  // Simulate the elevator
  simulate_elevator(passengers, MAX_PASSENGERS);

  return 0;
}