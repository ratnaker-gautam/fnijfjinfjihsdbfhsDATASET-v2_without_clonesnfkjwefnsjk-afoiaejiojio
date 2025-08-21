//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the elevator structure
struct elevator {
    int currentFloor;
    int maxPassengers;
    int numPassengers;
};

// Function to initialize the elevator
void initElevator(struct elevator* elevator, int currentFloor, int maxPassengers) {
    elevator->currentFloor = currentFloor;
    elevator->maxPassengers = maxPassengers;
    elevator->numPassengers = 0;
}

// Function to move the elevator
void moveElevator(struct elevator* elevator, int direction) {
    if (direction == 0) {
        // Go up
        elevator->currentFloor++;
    } else {
        // Go down
        elevator->currentFloor--;
    }
}

// Function to add passengers to the elevator
void addPassengers(struct elevator* elevator, int numPassengers) {
    if (elevator->numPassengers + numPassengers <= elevator->maxPassengers) {
        elevator->numPassengers += numPassengers;
    } else {
        printf("Sorry, the elevator is full. Please wait for the next one.\n");
    }
}

// Function to remove passengers from the elevator
void removePassengers(struct elevator* elevator, int numPassengers) {
    if (elevator->numPassengers >= numPassengers) {
        elevator->numPassengers -= numPassengers;
    } else {
        printf("Sorry, there are no passengers to remove.\n");
    }
}

// Function to simulate the elevator
int simulateElevator(struct elevator* elevator) {
    // Initialize the elevator
    initElevator(elevator, 0, 10);

    // Simulate the elevator
    int currentDirection = 1; // Go up by default
    int numPassengers = 0;

    srand(time(NULL));

    while (elevator->numPassengers > 0) {
        int randomDirection = rand() % 2;
        int randomNumPassengers = rand() % 5 + 1;

        if (randomDirection == 0 && currentDirection == 1) {
            currentDirection = -1; // Go down by default
            numPassengers = randomNumPassengers;
        } else if (randomDirection == 1 && currentDirection == -1) {
            currentDirection = 1; // Go up by default
            numPassengers = randomNumPassengers;
        } else if (randomDirection == 0 && currentDirection == 0) {
            currentDirection = -1; // Go down by default
            numPassengers = randomNumPassengers;
        } else if (randomDirection == 1 && currentDirection == 0) {
            currentDirection = 1; // Go up by default
            numPassengers = randomNumPassengers;
        } else if (randomDirection == 0 && currentDirection == 1) {
            currentDirection = -1; // Go down by default
            numPassengers = randomNumPassengers;
        } else if (randomDirection == 1 && currentDirection == -1) {
            currentDirection = 1; // Go up by default
            numPassengers = randomNumPassengers;
        } else {
            continue;
        }

        // Move the elevator
        moveElevator(elevator, currentDirection);

        // Add passengers to the elevator
        addPassengers(elevator, numPassengers);

        // Remove passengers from the elevator
        removePassengers(elevator, numPassengers);
    }

    // Print the final state of the elevator
    printf("The elevator has reached its destination. The final state is:\n");
    printf("Current floor: %d\n", elevator->currentFloor);
    printf("Number of passengers: %d\n", elevator->numPassengers);

    return elevator->numPassengers;
}

int main() {
    struct elevator elevator;
    initElevator(&elevator, 0, 10);

    int numPassengers = simulateElevator(&elevator);

    printf("The final number of passengers is: %d\n", numPassengers);

    return 0;
}