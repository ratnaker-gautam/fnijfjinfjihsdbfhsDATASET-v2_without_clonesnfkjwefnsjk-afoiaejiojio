//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: curious
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_FLOORS 5
#define BUTTONS_PER_FLOOR 2

typedef struct Elevator {
    int currentFloor;
    int targetFloor;
    int direction;
    int passengers;
} Elevator;

Elevator elevator;

void simulateElevator() {

    int i;

    // Randomly generate the target floor.
    elevator.targetFloor = rand() % MAX_FLOORS;

    // Check if the elevator is already at the target floor.
    if (elevator.currentFloor == elevator.targetFloor) {
        return;
    }

    // Determine the direction of travel.
    if (elevator.currentFloor < elevator.targetFloor) {
        elevator.direction = 1;
    } else {
        elevator.direction = -1;
    }

    // Simulate the elevator moving to the target floor.
    for (i = 0; i < 10; i++) {
        // Update the current floor.
        elevator.currentFloor += elevator.direction;

        // Print the current floor.
        printf("Current floor: %d\n", elevator.currentFloor);

        // Sleep for a random amount of time.
        sleep(rand() % 2);
    }

    // Print the target floor.
    printf("Target floor: %d\n", elevator.targetFloor);

    // Simulate the passengers exiting the elevator.
    elevator.passengers--;

    // Reset the elevator's state.
    elevator.currentFloor = 0;
    elevator.targetFloor = 0;
    elevator.direction = 0;
    elevator.passengers = 0;
}

int main() {

    // Initialize the elevator.
    elevator.currentFloor = 0;
    elevator.targetFloor = 0;
    elevator.direction = 0;
    elevator.passengers = 0;

    // Simulate the elevator.
    simulateElevator();

    // Repeat the simulation for a specified number of times.
    for (int i = 0; i < 10; i++) {
        simulateElevator();
    }

    return 0;
}