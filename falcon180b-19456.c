//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define maximum number of floors and elevators
#define MAX_FLOORS 10
#define MAX_ELEVATORS 2

// Define elevator structure
typedef struct {
    int currentFloor;
    int targetFloor;
    int direction;
} Elevator;

// Define elevator data
Elevator elevators[MAX_ELEVATORS];

// Define floor data
int floors[MAX_FLOORS];

// Define function prototypes
void initializeElevators();
void startElevators();
void simulateElevator();
void moveElevator();
int getRandomDestination(int currentFloor);

// Define main function
int main() {
    srand(time(NULL)); // Seed the random number generator

    // Initialize elevators
    initializeElevators();

    // Start elevators
    startElevators();

    // Simulate elevators
    for (int i = 0; i < 1000; i++) {
        simulateElevator();
    }

    return 0;
}

// Define initializeElevators function
void initializeElevators() {
    // Initialize elevator data
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        elevators[i].currentFloor = 0;
        elevators[i].targetFloor = 0;
        elevators[i].direction = 1;
    }
}

// Define startElevators function
void startElevators() {
    // Start elevators
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        elevators[i].targetFloor = getRandomDestination(elevators[i].currentFloor);
        elevators[i].direction = 1;
    }
}

// Define simulateElevator function
void simulateElevator() {
    // Simulate elevators
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        if (elevators[i].currentFloor == elevators[i].targetFloor) {
            elevators[i].targetFloor = getRandomDestination(elevators[i].currentFloor);
        }
        moveElevator(&elevators[i]);
    }
}

// Define moveElevator function
void moveElevator(Elevator* elevator) {
    if (elevator->direction == 1) {
        elevator->currentFloor++;
    } else {
        elevator->currentFloor--;
    }
}

// Define getRandomDestination function
int getRandomDestination(int currentFloor) {
    int destination;
    if (currentFloor == 0) {
        destination = rand() % MAX_FLOORS;
    } else if (currentFloor == MAX_FLOORS - 1) {
        destination = rand() % MAX_FLOORS;
    } else {
        destination = rand() % (MAX_FLOORS - 1) + 1;
    }
    return destination;
}