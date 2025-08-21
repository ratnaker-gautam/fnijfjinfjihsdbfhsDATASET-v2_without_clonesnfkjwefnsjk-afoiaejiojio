//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

#define MAX_FLOORS 10

typedef struct Elevator {
  int currentFloor;
  int targetFloor;
  int passengers;
  int direction;
} Elevator;

void simulateElevator(Elevator *elevator) {
  int currentFloor = elevator->currentFloor;
  int targetFloor = elevator->targetFloor;
  int passengers = elevator->passengers;

  // Check if the elevator is moving in the right direction
  if (elevator->direction == 1) {
    // Moving up
    if (currentFloor < targetFloor) {
      currentFloor++;
    } else {
      elevator->direction = 0;
    }
  } else if (elevator->direction == -1) {
    // Moving down
    if (currentFloor > targetFloor) {
      currentFloor--;
    } else {
      elevator->direction = 0;
    }
  }

  // Update the current floor
  elevator->currentFloor = currentFloor;

  // Print the current floor
  printf("Current floor: %d\n", currentFloor);

  // Check if the elevator is at the target floor
  if (currentFloor == targetFloor) {
    // Doors open
    printf("Doors open.\n");

    // Passengers get off
    elevator->passengers--;

    // Doors close
    printf("Doors close.\n");
  }
}

int main() {
  Elevator elevator;
  elevator.currentFloor = 1;
  elevator.targetFloor = 5;
  elevator.passengers = 2;
  elevator.direction = 1;

  simulateElevator(&elevator);

  return 0;
}