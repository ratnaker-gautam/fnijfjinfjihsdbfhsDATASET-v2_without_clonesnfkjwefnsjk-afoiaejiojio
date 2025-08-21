//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>

#define MAX_FLOORS 5

typedef struct elevator {
    int currentFloor;
    int targetFloor;
    int passengers;
    int direction;
} elevator;

elevator elevator_create() {
    elevator e;
    e.currentFloor = 1;
    e.targetFloor = 1;
    e.passengers = 0;
    e.direction = 0;
    return e;
}

void elevator_move(elevator *e) {
    int targetFloor = e->targetFloor;
    int currentFloor = e->currentFloor;
    int floors = MAX_FLOORS;

    if (currentFloor == targetFloor) {
        return;
    }

    e->direction = targetFloor - currentFloor;
    e->currentFloor += e->direction;

    if (e->currentFloor > floors) {
        e->currentFloor = floors;
    } else if (e->currentFloor < 1) {
        e->currentFloor = 1;
    }

    printf("Elevator is on floor %d.\n", e->currentFloor);
}

int main() {
    elevator e = elevator_create();

    elevator_move(&e);
    elevator_move(&e);
    elevator_move(&e);

    return 0;
}