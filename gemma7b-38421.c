//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>

#define NUM_FLOORS 5

typedef struct Elevator {
    int currentFloor;
    int targetFloor;
    int passengers;
    int direction;
} Elevator;

Elevator elevator;

void moveElevator() {
    int floorDifference;

    if (elevator.direction == 1) {
        elevator.currentFloor++;
    } else if (elevator.direction == -1) {
        elevator.currentFloor--;
    }

    floorDifference = elevator.targetFloor - elevator.currentFloor;

    if (floorDifference == 0) {
        elevator.passengers = 0;
        printf("Doors opening on floor %d.\n", elevator.currentFloor);
    } else if (floorDifference > 0) {
        printf("Elevator moving up to floor %d.\n", elevator.currentFloor);
    } else if (floorDifference < 0) {
        printf("Elevator moving down to floor %d.\n", elevator.currentFloor);
    }
}

void main() {
    elevator.currentFloor = 1;
    elevator.targetFloor = 3;
    elevator.passengers = 2;
    elevator.direction = 1;

    moveElevator();

    elevator.currentFloor = 4;
    elevator.targetFloor = 2;
    elevator.passengers = 4;
    elevator.direction = -1;

    moveElevator();

    elevator.currentFloor = 2;
    elevator.targetFloor = 5;
    elevator.passengers = 3;
    elevator.direction = 1;

    moveElevator();

    printf("End of simulation.\n");
}