//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>

#define MAX_FLOORS 10
#define MAX_CAPACITY 5

typedef struct {
    int currentFloor;
    int targetFloor;
    int passengers; // Current number of passengers on the elevator
    bool movingUp; // Direction of movement
} Elevator;

typedef struct {
    int calls[MAX_FLOORS]; // Array to store calls from each floor
} Building;

void initializeBuilding(Building *building) {
    for (int i = 0; i < MAX_FLOORS; i++) {
        building->calls[i] = 0;
    }
}

void initializeElevator(Elevator *elevator) {
    elevator->currentFloor = 0;
    elevator->targetFloor = 0;
    elevator->passengers = 0;
    elevator->movingUp = true;
}

void callElevator(Building *building, int floor) {
    if (floor >= 0 && floor < MAX_FLOORS) {
        building->calls[floor] = 1; // Mark this floor as a call
    }
}

void moveElevator(Elevator *elevator) {
    if (elevator->movingUp) {
        if (elevator->currentFloor < MAX_FLOORS - 1) {
            elevator->currentFloor++;
        } else {
            elevator->movingUp = false; // Change direction if reached top
        }
    } else {
        if (elevator->currentFloor > 0) {
            elevator->currentFloor--;
        } else {
            elevator->movingUp = true; // Change direction if reached bottom
        }
    }
}

void updateElevator(Elevator *elevator, Building *building) {
    // Check if the elevator has any calls to answer
    if (building->calls[elevator->currentFloor]) {
        building->calls[elevator->currentFloor] = 0; // Reset the call
        printf("Elevator arrived at floor %d\n", elevator->currentFloor);
        // Simulate boarding and alighting passengers
        int boarding = rand() % (MAX_CAPACITY - elevator->passengers + 1);
        elevator->passengers += boarding;
        printf("%d passengers boarded. Total passengers: %d\n", boarding, elevator->passengers);
        if (elevator->passengers > MAX_CAPACITY) {
            printf("Elevator is at full capacity! Refusing to board more passengers.\n");
            elevator->passengers = MAX_CAPACITY; // Limit the passengers to max capacity
        }
        // Simulate alighting passengers randomly
        int alighting = rand() % (elevator->passengers + 1);
        elevator->passengers -= alighting;
        printf("%d passengers alighted. Remaining passengers: %d\n\n", alighting, elevator->passengers);
    }
    // Move the elevator
    moveElevator(elevator);
}

void displayElevatorStatus(Elevator *elevator) {
    printf("Elevator is currently at floor %d with %d passengers.\n", elevator->currentFloor, elevator->passengers);
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    Building building;
    Elevator elevator;

    initializeBuilding(&building);
    initializeElevator(&elevator);

    int simulationTime = 20; // Run the simulation for a specified time
    for (int t = 0; t < simulationTime; t++) {
        int randomFloor = rand() % MAX_FLOORS;
        callElevator(&building, randomFloor);
        printf("Call received at floor %d\n", randomFloor);
        
        updateElevator(&elevator, &building);
        displayElevatorStatus(&elevator);
        
        sleep(1); // Wait for a second to simulate real-time movement
    }

    printf("Simulation ended. Final elevator status: Floor %d, Passengers %d\n", elevator.currentFloor, elevator.passengers);
    return 0;
}