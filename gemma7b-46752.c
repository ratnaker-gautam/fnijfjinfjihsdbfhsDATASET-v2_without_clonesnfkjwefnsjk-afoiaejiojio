//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

#define NUM_FLOORS 5

typedef struct Elevator {
  int currentFloor;
  int targetFloor;
  int passengers;
  int direction;
} Elevator;

void simulateElevator(Elevator *elevator) {
  // Move the elevator to the target floor
  while (elevator->currentFloor != elevator->targetFloor) {
    // Go up if the target floor is higher
    if (elevator->targetFloor > elevator->currentFloor) {
      elevator->currentFloor++;
    }
    // Go down if the target floor is lower
    else if (elevator->targetFloor < elevator->currentFloor) {
      elevator->currentFloor--;
    }
  }

  // Passengers get off at the target floor
  elevator->passengers--;

  // Elevator is empty, reset target floor and direction
  if (elevator->passengers == 0) {
    elevator->targetFloor = 0;
    elevator->direction = 0;
  }
}

int main() {
  // Create an elevator
  Elevator elevator;
  elevator.currentFloor = 1;
  elevator.targetFloor = 3;
  elevator.passengers = 2;
  elevator.direction = 1;

  // Simulate the elevator
  simulateElevator(&elevator);

  // Print the final state of the elevator
  printf("Current floor: %d\n", elevator.currentFloor);
  printf("Passengers: %d\n", elevator.passengers);

  return 0;
}