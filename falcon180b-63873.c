//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Elevator structure
typedef struct {
    int currentFloor;
    int destinationFloor;
} Elevator;

// Building structure
typedef struct {
    int numFloors;
    int numElevators;
    Elevator elevators[10];
} Building;

// Initialize building
void initializeBuilding(Building* b) {
    b->numFloors = 10;
    b->numElevators = 3;

    for (int i = 0; i < b->numElevators; i++) {
        b->elevators[i].currentFloor = 1;
        b->elevators[i].destinationFloor = 1;
    }
}

// Move elevator to destination floor
void moveElevator(Building* b, int elevatorIndex) {
    Elevator* e = &b->elevators[elevatorIndex];

    if (e->currentFloor == e->destinationFloor) {
        return;
    }

    if (e->currentFloor < e->destinationFloor) {
        e->currentFloor++;
    } else {
        e->currentFloor--;
    }
}

// Simulate elevator movement
void simulateElevatorMovement(Building* b, int elevatorIndex, int time) {
    Elevator* e = &b->elevators[elevatorIndex];

    if (e->currentFloor == e->destinationFloor) {
        return;
    }

    if (time % 2 == 0) {
        moveElevator(b, elevatorIndex);
    }
}

// Simulate elevator requests
void simulateElevatorRequests(Building* b, int time) {
    for (int i = 0; i < b->numElevators; i++) {
        Elevator* e = &b->elevators[i];

        if (e->currentFloor == 1 && e->destinationFloor > 1) {
            e->destinationFloor = 1;
        } else if (e->currentFloor == b->numFloors && e->destinationFloor < b->numFloors) {
            e->destinationFloor = b->numFloors;
        }
    }
}

// Print elevator status
void printElevatorStatus(Building* b, int elevatorIndex) {
    Elevator* e = &b->elevators[elevatorIndex];

    printf("Elevator %d: Current floor %d, destination floor %d\n", elevatorIndex + 1, e->currentFloor, e->destinationFloor);
}

// Main function
int main() {
    Building b;
    initializeBuilding(&b);

    int time = 0;
    while (time < 100) {
        simulateElevatorRequests(&b, time);
        simulateElevatorMovement(&b, 0, time);
        simulateElevatorMovement(&b, 1, time);
        simulateElevatorMovement(&b, 2, time);

        printElevatorStatus(&b, 0);
        printElevatorStatus(&b, 1);
        printElevatorStatus(&b, 2);

        time++;
        printf("\n");
    }

    return 0;
}