//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of passengers
#define MAX_PASSENGERS 10

// Define the elevator floor numbers
#define NUM_FLOORS 5

// Define the elevator state
typedef enum ElevatorState { IDLE, MOVING, DOOR_OPEN } ElevatorState;

// Define the elevator structure
typedef struct Elevator {
    int currentFloor;
    int passengers[MAX_PASSENGERS];
    ElevatorState state;
} Elevator;

// Function to simulate the elevator movement
void simulateElevator(Elevator *elevator) {
    // Check if the elevator is idle
    if (elevator->state == IDLE) {
        // Get the destination floor
        int destinationFloor = getRandomFloor();

        // Move the elevator to the destination floor
        elevator->state = MOVING;
        elevator->currentFloor = destinationFloor;

        // Open the elevator door
        elevator->state = DOOR_OPEN;

        // Simulate the time it takes to load and unload passengers
        sleep(2);

        // Close the elevator door
        elevator->state = MOVING;

        // Move the elevator to the next floor
        elevator->currentFloor++;

        // Check if the elevator is at the top floor
        if (elevator->currentFloor == NUM_FLOORS - 1) {
            elevator->state = IDLE;
        }
    }
}

// Function to get a random floor number
int getRandomFloor() {
    return rand() % NUM_FLOORS;
}

int main() {
    // Create an elevator
    Elevator elevator;
    elevator.currentFloor = 0;
    elevator.passengers[0] = 1;
    elevator.passengers[1] = 2;
    elevator.passengers[2] = 3;
    elevator.state = IDLE;

    // Simulate the elevator
    while (1) {
        simulateElevator(&elevator);
    }

    return 0;
}