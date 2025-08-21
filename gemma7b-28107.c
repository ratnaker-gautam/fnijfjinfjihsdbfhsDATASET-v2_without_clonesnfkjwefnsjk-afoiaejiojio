//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 10

typedef struct Elevator {
    int currentFloor;
    int targetFloor;
    int passengers;
    int direction;
} Elevator;

Elevator elevator;

void simulateElevator() {
    int targetFloor;

    // Randomly select a target floor
    targetFloor = rand() % MAX_FLOORS + 1;

    // Check if the elevator is already on that floor
    if (elevator.currentFloor == targetFloor) {
        printf("The elevator is already on floor %d.\n", targetFloor);
    } else {
        // Calculate the direction of travel
        int direction = targetFloor - elevator.currentFloor;

        // Move the elevator in the direction of travel
        elevator.currentFloor += direction;

        // Passengers get off and on
        elevator.passengers += direction;

        // Print the elevator's current floor
        printf("The elevator is on floor %d.\n", elevator.currentFloor);
    }
}

int main() {
    // Initialize the elevator
    elevator.currentFloor = 1;
    elevator.targetFloor = 0;
    elevator.passengers = 0;
    elevator.direction = 0;

    // Simulate the elevator
    for (int i = 0; i < 10; i++) {
        simulateElevator();
    }

    return 0;
}