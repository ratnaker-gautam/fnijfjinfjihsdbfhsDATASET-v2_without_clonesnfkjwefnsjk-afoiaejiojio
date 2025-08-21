//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define PASSENGER_CAPACITY 10
#define ELEVATOR_SPEED 2

// Elevator structure
typedef struct {
    int currentFloor;
    int destinationFloor;
    int passengerCount;
} Elevator;

// Building structure
typedef struct {
    int numElevators;
    Elevator elevators[NUM_ELEVATORS];
} Building;

// Initialize building with elevators
void initializeBuilding(Building* building) {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        building->elevators[i].currentFloor = 0;
        building->elevators[i].destinationFloor = 0;
        building->elevators[i].passengerCount = 0;
    }
}

// Move elevator to destination floor
void moveElevator(Elevator* elevator, int destinationFloor) {
    int direction = (destinationFloor > elevator->currentFloor)? 1 : -1;
    elevator->currentFloor += direction;
}

// Check if elevator is at destination floor
int isElevatorAtDestination(Elevator* elevator) {
    return (elevator->currentFloor == elevator->destinationFloor);
}

// Update elevator position based on speed
void updateElevatorPosition(Elevator* elevator, int speed) {
    if (!isElevatorAtDestination(elevator)) {
        moveElevator(elevator, elevator->destinationFloor);
    }
}

// Add passenger to elevator
void addPassenger(Elevator* elevator) {
    elevator->passengerCount++;
}

// Remove passenger from elevator
void removePassenger(Elevator* elevator) {
    elevator->passengerCount--;
}

// Simulate elevator movement and passenger requests
void simulate(Building* building, int numPassengers) {
    srand(time(NULL));

    for (int i = 0; i < numPassengers; i++) {
        int elevatorIndex = rand() % NUM_ELEVATORS;
        int sourceFloor = rand() % NUM_FLOORS;
        int destinationFloor = rand() % NUM_FLOORS;

        Elevator* elevator = &building->elevators[elevatorIndex];
        moveElevator(elevator, sourceFloor);
        addPassenger(elevator);

        while (!isElevatorAtDestination(elevator)) {
            updateElevatorPosition(elevator, ELEVATOR_SPEED);
        }

        removePassenger(elevator);
        moveElevator(elevator, destinationFloor);
    }
}

int main() {
    Building building;
    initializeBuilding(&building);

    int numPassengers = 50;
    simulate(&building, numPassengers);

    return 0;
}