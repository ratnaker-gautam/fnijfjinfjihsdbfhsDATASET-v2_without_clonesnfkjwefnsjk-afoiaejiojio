//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_FLOORS 5

typedef struct Elevator {
  int currentFloor;
  int targetFloor;
  int passengers;
  int doorsOpen;
} Elevator;

Elevator elevator;

void openDoors() {
  elevator.doorsOpen = 1;
  printf("Doors are open on floor %d.\n", elevator.currentFloor);
  sleep(2);
  elevator.doorsOpen = 0;
}

void moveElevator() {
  int direction = 0;
  if (elevator.targetFloor > elevator.currentFloor) {
    direction = 1;
  } else if (elevator.targetFloor < elevator.currentFloor) {
    direction = -1;
  }

  elevator.currentFloor += direction;
  printf("Elevator moves to floor %d.\n", elevator.currentFloor);
  sleep(1);
}

void addPassenger() {
  elevator.passengers++;
  printf("Passenger added to the elevator.\n");
}

void removePassenger() {
  elevator.passengers--;
  printf("Passenger removed from the elevator.\n");
}

int main() {
  elevator.currentFloor = 1;
  elevator.targetFloor = 3;
  elevator.passengers = 0;
  elevator.doorsOpen = 0;

  while (elevator.currentFloor != elevator.targetFloor) {
    moveElevator();
    openDoors();
  }

  openDoors();
  printf("The elevator has reached floor %d.\n", elevator.currentFloor);

  return 0;
}