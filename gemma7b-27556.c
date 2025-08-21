//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10

#define UP_BUTTON_PRESS 1
#define DOWN_BUTTON_PRESS 0

typedef struct Elevator {
  int currentFloor;
  int direction;
  int passengers;
  int targetFloor;
} Elevator;

Elevator elevator;

void simulate() {
  int i;
  time_t t;

  elevator.currentFloor = 1;
  elevator.direction = UP_BUTTON_PRESS;
  elevator.passengers = 0;
  elevator.targetFloor = 5;

  t = time(NULL);
  for (i = 0; i < 10; i++) {
    printf("Floor %d, passengers: %d, direction: %s\n", elevator.currentFloor, elevator.passengers, elevator.direction == UP_BUTTON_PRESS ? "Up" : "Down");
    sleep(1);
  }

  elevator.currentFloor = elevator.targetFloor;
  elevator.direction = DOWN_BUTTON_PRESS;
  elevator.passengers = 2;
  elevator.targetFloor = 3;

  t = time(NULL);
  for (i = 0; i < 10; i++) {
    printf("Floor %d, passengers: %d, direction: %s\n", elevator.currentFloor, elevator.passengers, elevator.direction == UP_BUTTON_PRESS ? "Up" : "Down");
    sleep(1);
  }

  elevator.currentFloor = elevator.targetFloor;
  elevator.direction = UP_BUTTON_PRESS;
  elevator.passengers = 1;
  elevator.targetFloor = 8;

  t = time(NULL);
  for (i = 0; i < 10; i++) {
    printf("Floor %d, passengers: %d, direction: %s\n", elevator.currentFloor, elevator.passengers, elevator.direction == UP_BUTTON_PRESS ? "Up" : "Down");
    sleep(1);
  }
}

int main() {
  simulate();

  return 0;
}