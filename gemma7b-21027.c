//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOOR 10

typedef struct Elevator {
    int currentFloor;
    int targetFloor;
    int direction;
    int passengers;
} Elevator;

void moveElevator(Elevator *elevator) {
    int targetFloor = elevator->targetFloor;
    int currentFloor = elevator->currentFloor;
    int direction = elevator->direction;

    if (direction == 1) { // Upward
        if (currentFloor < targetFloor) {
            elevator->currentFloor++;
            printf("Elevator moving up to floor %d...\n", elevator->currentFloor);
        } else {
            elevator->currentFloor = targetFloor;
            printf("Elevator reached floor %d.\n", elevator->currentFloor);
        }
    } else if (direction == -1) { // Downward
        if (currentFloor > targetFloor) {
            elevator->currentFloor--;
            printf("Elevator moving down to floor %d...\n", elevator->currentFloor);
        } else {
            elevator->currentFloor = targetFloor;
            printf("Elevator reached floor %d.\n", elevator->currentFloor);
        }
    }
}

int main() {
    time_t t;
    srand(time(&t));

    Elevator elevator;
    elevator.currentFloor = 1;
    elevator.targetFloor = rand() % MAX_FLOOR + 1;
    elevator.direction = rand() % 2 - 1;
    elevator.passengers = rand() % 5 + 1;

    moveElevator(&elevator);

    return 0;
}