//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: enthusiastic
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
    int currentFloor = elevator.currentFloor;
    int targetFloor = elevator.targetFloor;

    if (currentFloor == targetFloor) {
        elevator.passengers = 0;
        elevator.direction = 0;
    } else if (currentFloor < targetFloor) {
        elevator.direction = 1;
    } else {
        elevator.direction = -1;
    }

    currentFloor += elevator.direction;
    elevator.currentFloor = currentFloor;
}

void addPassenger() {
    if (elevator.passengers < 10) {
        elevator.passengers++;
    }
}

int main() {
    elevator.currentFloor = 1;
    elevator.targetFloor = 3;
    elevator.passengers = 2;
    elevator.direction = 1;

    moveElevator();
    addPassenger();
    moveElevator();

    printf("Current floor: %d\n", elevator.currentFloor);
    printf("Passengers: %d\n", elevator.passengers);

    return 0;
}