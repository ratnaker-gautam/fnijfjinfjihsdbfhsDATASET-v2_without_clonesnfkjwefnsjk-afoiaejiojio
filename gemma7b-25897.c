//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of passengers
#define MAX_PASSENGERS 10

// Define the elevator floor numbers
#define NUM_FLOORS 5

// Define the elevator state
typedef enum { IDLE, MOVING, DOOR_OPEN } ElevatorState;

// Create an elevator structure
typedef struct Elevator {
    int currentFloor;
    int passengers;
    ElevatorState state;
} Elevator;

// Function to simulate the elevator movement
void simulateElevator(Elevator *elevator) {
    // Generate a random destination floor
    int destinationFloor = rand() % NUM_FLOORS;

    // Check if the elevator is already at the destination floor
    if (elevator->currentFloor == destinationFloor) {
        return;
    }

    // Set the elevator state to MOVING
    elevator->state = MOVING;

    // Calculate the direction of travel
    int direction = destinationFloor - elevator->currentFloor;

    // Move the elevator to the destination floor
    for (int i = 0; i < direction; i++) {
        elevator->currentFloor++;
        printf("Elevator moving to floor %d.\n", elevator->currentFloor);
        sleep(1);
    }

    // Set the elevator state to IDLE
    elevator->state = IDLE;

    // Print the elevator's arrival at the destination floor
    printf("Elevator arrived at floor %d.\n", destinationFloor);
}

int main() {
    // Create an elevator
    Elevator elevator;
    elevator.currentFloor = 1;
    elevator.passengers = 0;
    elevator.state = IDLE;

    // Simulate the elevator
    while (1) {
        simulateElevator(&elevator);
    }

    return 0;
}