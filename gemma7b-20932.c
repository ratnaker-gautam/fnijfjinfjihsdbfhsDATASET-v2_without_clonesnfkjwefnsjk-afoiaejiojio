//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>

// Define the elevator structure
typedef struct Elevator {
    int currentFloor;
    int targetFloor;
    int passengers;
    int direction;
} Elevator;

// Create an array of elevators
Elevator elevators[10];

// Function to move the elevator to the target floor
void moveElevator(int elevatorIndex) {
    int currentFloor = elevators[elevatorIndex].currentFloor;
    int targetFloor = elevators[elevatorIndex].targetFloor;

    // Calculate the direction of travel
    int direction = targetFloor - currentFloor;

    // Move the elevator in the direction of travel
    if (direction > 0) {
        for (int i = currentFloor; i < targetFloor; i++) {
            elevators[elevatorIndex].currentFloor++;
            printf("Elevator %d is on floor %d.\n", elevatorIndex, elevators[elevatorIndex].currentFloor);
            sleep(1);
        }
    } else if (direction < 0) {
        for (int i = currentFloor; i > targetFloor; i--) {
            elevators[elevatorIndex].currentFloor--;
            printf("Elevator %d is on floor %d.\n", elevatorIndex, elevators[elevatorIndex].currentFloor);
            sleep(1);
        }
    }

    // The elevator has reached the target floor
    elevators[elevatorIndex].currentFloor = targetFloor;
}

// Main function
int main() {
    // Initialize the elevators
    for (int i = 0; i < 10; i++) {
        elevators[i].currentFloor = 1;
        elevators[i].targetFloor = 5;
        elevators[i].passengers = 0;
        elevators[i].direction = 0;
    }

    // Move the elevators to their target floors
    for (int i = 0; i < 10; i++) {
        moveElevator(i);
    }

    return 0;
}