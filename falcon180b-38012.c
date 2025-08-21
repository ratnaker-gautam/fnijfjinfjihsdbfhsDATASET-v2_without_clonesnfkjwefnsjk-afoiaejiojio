//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3

typedef struct {
    int currentFloor;
    int destinationFloor;
    int direction;
    int elevatorNumber;
} elevator;

elevator elevators[NUM_ELEVATORS];
int floors[NUM_FLOORS];

void initialize() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].currentFloor = 1;
        elevators[i].destinationFloor = 0;
        elevators[i].direction = 1;
        elevators[i].elevatorNumber = i;
    }

    for (int i = 0; i < NUM_FLOORS; i++) {
        floors[i] = 0;
    }
}

void moveElevator(int elevatorNumber) {
    if (elevators[elevatorNumber].currentFloor == elevators[elevatorNumber].destinationFloor) {
        if (elevators[elevatorNumber].direction == 1) {
            elevators[elevatorNumber].direction = -1;
        } else {
            elevators[elevatorNumber].direction = 1;
        }
    }

    if (elevators[elevatorNumber].direction == 1) {
        elevators[elevatorNumber].currentFloor++;
    } else {
        elevators[elevatorNumber].currentFloor--;
    }

    if (elevators[elevatorNumber].currentFloor == floors[elevators[elevatorNumber].destinationFloor]) {
        elevators[elevatorNumber].destinationFloor = 0;
    }
}

void requestElevator(int floor, int elevatorNumber) {
    if (elevators[elevatorNumber].destinationFloor == 0) {
        elevators[elevatorNumber].destinationFloor = floor;
    }
}

void main() {
    srand(time(0));

    initialize();

    int personCount = rand() % 10 + 1;

    for (int i = 0; i < personCount; i++) {
        int floor = rand() % NUM_FLOORS;
        int elevatorNumber = rand() % NUM_ELEVATORS;

        requestElevator(floor, elevatorNumber);

        printf("Person %d requests the elevator at floor %d\n", i + 1, floor);
    }

    for (int i = 0; i < NUM_ELEVATORS; i++) {
        while (elevators[i].destinationFloor!= 0) {
            moveElevator(i);
        }
    }

    printf("All people have reached their destinations.\n");
}