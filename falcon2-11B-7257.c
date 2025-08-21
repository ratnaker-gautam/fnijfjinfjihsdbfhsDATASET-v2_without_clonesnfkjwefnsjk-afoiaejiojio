//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL)); // Initialize random number generator

    // Define elevator state variables
    int currentFloor = 1;
    int elevatorFloor = 0;
    int destinationFloor = 0;

    // Define elevator movement variables
    int movement = 0;
    int direction = 0;

    // Initialize elevator
    printf("Initializing elevator...\n");
    printf("Current floor: %d\n", currentFloor);

    // Begin elevator simulation loop
    while (1) {
        // Randomly select a movement direction
        direction = rand() % 2;
        if (direction == 0) {
            movement = -1; // Move down
        } else {
            movement = 1; // Move up
        }

        // Randomly select a floor to move to
        elevatorFloor = rand() % 10;

        // Update current floor
        currentFloor += movement;

        // Check for destination reached
        if (currentFloor == destinationFloor) {
            printf("Elevator has reached destination floor %d\n", currentFloor);
            break;
        }

        // Check for floor limits
        if (currentFloor < 1) {
            currentFloor = 1;
            printf("Elevator has reached floor %d\n", currentFloor);
        } else if (currentFloor > 10) {
            currentFloor = 10;
            printf("Elevator has reached floor %d\n", currentFloor);
        }

        // Print current floor
        printf("Current floor: %d\n", currentFloor);

        // Print elevator movement
        printf("Elevator moving %s\n", (movement < 0? "down" : "up"));

        // Sleep to simulate movement
        sleep(rand() % 5);
    }

    return 0;
}