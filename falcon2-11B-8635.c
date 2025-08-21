//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_FLOORS 10
#define MAX_PASSENGERS 5

// Struct for a floor in the building
typedef struct {
    int floor;
    int passengers;
} Floor;

// Struct for an elevator
typedef struct {
    int currentFloor;
    int maxCapacity;
    int numPassengers;
    Floor floors[MAX_FLOORS];
} Elevator;

void moveElevator(Elevator* elevator) {
    // Move the elevator to the next floor
    elevator->currentFloor++;
    if (elevator->currentFloor > MAX_FLOORS) {
        elevator->currentFloor = 0;
    }
}

void servePassengers(Elevator* elevator) {
    // Remove passengers from the elevator and serve them
    for (int i = 0; i < elevator->numPassengers; i++) {
        printf("Serving passenger %d on floor %d\n", i + 1, elevator->floors[elevator->currentFloor].floor);
    }
}

int main() {
    // Create a new elevator
    Elevator elevator;
    elevator.currentFloor = 0;
    elevator.maxCapacity = MAX_PASSENGERS;
    elevator.numPassengers = 0;

    // Create a queue to store passengers waiting for the elevator
    int passengers[MAX_PASSENGERS];

    // Main simulation loop
    while (true) {
        // Move the elevator to the next floor
        moveElevator(&elevator);

        // Check if there are any passengers waiting on the current floor
        if (elevator.numPassengers > 0) {
            // Add passengers to the queue
            for (int i = 0; i < elevator.numPassengers; i++) {
                passengers[i] = elevator.floors[elevator.currentFloor].passengers;
            }
            // Clear the floor's passengers
            elevator.floors[elevator.currentFloor].passengers = 0;

            // Move the elevator back up to serve passengers
            elevator.currentFloor--;
        }

        // Serve the passengers in the queue
        servePassengers(&elevator);
    }

    // Simulation finished
    printf("Simulation finished\n");

    return 0;
}