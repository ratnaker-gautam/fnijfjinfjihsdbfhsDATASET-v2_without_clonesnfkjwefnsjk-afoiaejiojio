//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

#define MAX_FLOORS 10

typedef struct elevator {
  int currentFloor;
  int targetFloor;
  int direction;
  int passengers;
} elevator;

void moveElevator(elevator *elevate) {
  int floorsToGo;

  if (elevate->direction == 0) {
    floorsToGo = elevate->targetFloor - elevate->currentFloor;
  } else if (elevate->direction == 1) {
    floorsToGo = elevate->currentFloor - elevate->targetFloor;
  }

  printf("The elevator is moving towards floor %d. ", elevate->targetFloor);

  for (int i = 0; i < floorsToGo; i++) {
    elevate->currentFloor++;

    if (elevate->direction == 0) {
      printf("The elevator is on floor %d. ", elevate->currentFloor);
    } else if (elevate->direction == 1) {
      printf("The elevator is on floor %d. ", elevate->currentFloor);
    }

    sleep(1);
  }

  elevate->currentFloor = elevate->targetFloor;
  elevate->direction = 0;
  printf("The elevator has reached floor %d. ", elevate->currentFloor);

  return;
}

int main() {
  elevator elevate;
  elevate.currentFloor = 1;
  elevate.targetFloor = 5;
  elevate.direction = 0;
  elevate.passengers = 0;

  moveElevator(&elevate);

  return 0;
}