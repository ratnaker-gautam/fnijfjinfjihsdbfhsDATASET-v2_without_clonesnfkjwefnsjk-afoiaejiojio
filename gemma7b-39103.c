//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: irregular
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 5
#define BUTTONS_PER_FLOOR 3
#define DOOR_OPEN_TIME 2

int currentFloor = 1;
int targetFloor = 1;
int passengers = 0;

void openDoors() {
  printf("Doors opening on floor %d...\n", targetFloor);
  sleep(DOOR_OPEN_TIME);
  printf("Doors closing...\n");
}

void moveElevator() {
  int direction = targetFloor - currentFloor;
  int floorsTraversed = abs(direction);

  for (int i = 0; i < floorsTraversed; i++) {
    currentFloor++;
    printf("Elevator moving to floor %d...\n", currentFloor);
    sleep(1);
  }

  currentFloor = targetFloor;
}

void addPassenger() {
  passengers++;
  printf("Passenger added to the elevator.\n");
}

void removePassenger() {
  passengers--;
  printf("Passenger removed from the elevator.\n");
}

int main() {
  srand(time(NULL));

  while (1) {
    int choice = rand() % 5;

    switch (choice) {
      case 0:
        addPassenger();
        break;
      case 1:
        removePassenger();
        break;
      case 2:
        targetFloor = rand() % MAX_FLOORS + 1;
        moveElevator();
        openDoors();
        break;
    }
  }

  return 0;
}