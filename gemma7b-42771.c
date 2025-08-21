//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define FLOORS 5
#define MAX_PIDS 10

typedef struct Elevator {
    int currentFloor;
    int destinationFloor;
    int passengers[MAX_PIDS];
    int numPassengers;
    int direction;
} Elevator;

Elevator elevators[FLOORS];

void simulateElevator(int floor) {
    int i;
    for (i = 0; i < FLOORS; i++) {
        if (elevators[i].currentFloor == floor) {
            elevators[i].currentFloor = elevators[i].destinationFloor;
            elevators[i].direction = 0;
            elevators[i].numPassengers = 0;
        }
    }
}

void addPassenger(int floor, int numPassengers) {
    int i;
    for (i = 0; i < MAX_PIDS; i++) {
        if (elevators[floor].passengers[i] == 0) {
            elevators[floor].passengers[i] = numPassengers;
            elevators[floor].numPassengers++;
            return;
        }
    }
    printf("Error: No space for passengers.\n");
}

int main() {
    int i, floor, numPassengers;

    // Initialize elevators
    for (i = 0; i < FLOORS; i++) {
        elevators[i].currentFloor = i;
        elevators[i].destinationFloor = -1;
        elevators[i].numPassengers = 0;
        elevators[i].direction = 0;
    }

    // Simulate elevator movement
    simulateElevator(0);

    // Add passengers
    addPassenger(2, 3);
    addPassenger(3, 2);

    // Simulate elevator movement
    simulateElevator(4);

    // Print elevator status
    for (i = 0; i < FLOORS; i++) {
        printf("Elevator %d: Current floor %d, Destination floor %d, Number of passengers %d\n", i, elevators[i].currentFloor, elevators[i].destinationFloor, elevators[i].numPassengers);
    }

    return 0;
}