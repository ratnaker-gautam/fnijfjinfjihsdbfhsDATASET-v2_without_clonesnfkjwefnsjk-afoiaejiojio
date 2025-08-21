//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

// Define the number of floors in the elevator
#define NUM_FLOORS 5

// Define the elevator floor numbers
#define FLOOR_1 1
#define FLOOR_2 2
#define FLOOR_3 3
#define FLOOR_4 4
#define FLOOR_5 5

// Define the elevator door status
#define DOOR_CLOSED 0
#define DOOR_OPEN 1

// Define the elevator direction
#define UP 0
#define DOWN 1

// Define the elevator current floor
#define CURRENT_FLOOR 1

// Define the elevator target floor
#define TARGET_FLOOR 3

// Structure to represent an elevator
typedef struct Elevator {
    int currentFloor;
    int targetFloor;
    int doorStatus;
    int direction;
} Elevator;

// Function to simulate the elevator movement
void simulateElevator(Elevator *elevator) {

    // Check if the elevator door is open
    if (elevator->doorStatus == DOOR_OPEN) {
        // Wait for the passenger to exit
        printf("Please exit the elevator.\n");
        elevator->doorStatus = DOOR_CLOSED;
    }

    // Check if the elevator is moving
    if (elevator->direction == UP) {
        // Increment the current floor
        elevator->currentFloor++;

        // Check if the target floor has been reached
        if (elevator->currentFloor == elevator->targetFloor) {
            elevator->direction = DOWN;
            elevator->currentFloor = elevator->targetFloor;
            printf("Reached target floor.\n");
        }
    } else if (elevator->direction == DOWN) {
        // Decrement the current floor
        elevator->currentFloor--;

        // Check if the target floor has been reached
        if (elevator->currentFloor == elevator->targetFloor) {
            elevator->direction = UP;
            elevator->currentFloor = elevator->targetFloor;
            printf("Reached target floor.\n");
        }
    }
}

int main() {

    // Create an elevator structure
    Elevator elevator;
    elevator.currentFloor = CURRENT_FLOOR;
    elevator.targetFloor = TARGET_FLOOR;
    elevator.doorStatus = DOOR_CLOSED;
    elevator.direction = UP;

    // Simulate the elevator movement
    simulateElevator(&elevator);

    return 0;
}