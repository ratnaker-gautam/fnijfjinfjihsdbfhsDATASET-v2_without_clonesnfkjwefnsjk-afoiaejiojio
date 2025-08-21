//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

#define MAX_FLOORS 5

typedef struct Elevator {
    int currentFloor;
    int targetFloor;
    int direction;
    int passengers;
} Elevator;

void simulateElevator(Elevator *elevator) {
    // Calculate the distance to the target floor
    int distance = abs(elevator->currentFloor - elevator->targetFloor);

    // Move the elevator in the direction of the target floor
    switch (elevator->direction) {
        case 0:
            elevator->currentFloor++;
            break;
        case 1:
            elevator->currentFloor--;
            break;
    }

    // Check if the elevator has reached the target floor
    if (elevator->currentFloor == elevator->targetFloor) {
        // Stop the elevator
        elevator->direction = -1;

        // Open the elevator doors
        printf("Doors opening on floor %d.\n", elevator->currentFloor);
    }
}

int main() {
    Elevator elevator;

    // Initialize the elevator
    elevator.currentFloor = 1;
    elevator.targetFloor = 3;
    elevator.direction = 0;
    elevator.passengers = 0;

    // Simulate the elevator
    simulateElevator(&elevator);

    return 0;
}