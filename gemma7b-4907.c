//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>

#define MAX_FLOORS 10

typedef struct Elevator {
  int currentFloor;
  int targetFloor;
  int passengers;
  int direction;
} Elevator;

void moveElevator(Elevator *elevator) {
  int targetFloor = elevator->targetFloor;
  int currentFloor = elevator->currentFloor;

  if (targetFloor - currentFloor > 0) {
    elevator->direction = 1;
  } else if (targetFloor - currentFloor < 0) {
    elevator->direction = -1;
  } else {
    elevator->direction = 0;
  }

  if (elevator->direction == 1) {
    currentFloor++;
    elevator->currentFloor = currentFloor;
  } else if (elevator->direction == -1) {
    currentFloor--;
    elevator->currentFloor = currentFloor;
  }

  if (currentFloor == targetFloor) {
    elevator->passengers = 0;
    elevator->currentFloor = 0;
  }
}

int main() {
  Elevator elevator;
  elevator.currentFloor = 1;
  elevator.targetFloor = 5;
  elevator.passengers = 2;

  moveElevator(&elevator);

  printf("Current floor: %d\n", elevator.currentFloor);
  printf("Target floor: %d\n", elevator.targetFloor);
  printf("Passengers: %d\n", elevator.passengers);

  return 0;
}