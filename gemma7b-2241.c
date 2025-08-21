//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

#define MAX_FLOORS 10

typedef struct Elevator {
    int currentFloor;
    int targetFloor;
    int direction;
    int passengers;
} Elevator;

Elevator elevator;

void moveElevator() {
    int currentFloor = elevator.currentFloor;
    int targetFloor = elevator.targetFloor;

    // Calculate the direction of movement
    int direction = targetFloor - currentFloor;

    // Move the elevator in the direction of movement
    if (direction > 0) {
        // Move up
        for (int i = currentFloor; i < targetFloor; i++) {
            elevator.currentFloor++;
            printf("Elevator moving up to floor %d\n", elevator.currentFloor);
        }
    } else if (direction < 0) {
        // Move down
        for (int i = currentFloor; i > targetFloor; i--) {
            elevator.currentFloor--;
            printf("Elevator moving down to floor %d\n", elevator.currentFloor);
        }
    }

    // Reach the target floor
    elevator.currentFloor = targetFloor;

    // Print the elevator's current floor
    printf("Elevator stopped at floor %d\n", elevator.currentFloor);
}

int main() {
    // Initialize the elevator
    elevator.currentFloor = 1;
    elevator.targetFloor = 5;
    elevator.direction = 1;
    elevator.passengers = 2;

    // Move the elevator
    moveElevator();

    return 0;
}