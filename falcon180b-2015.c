//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

#define MAX_FLOORS 20
#define MAX_PASSENGERS 20

// Define the structure for the elevator
typedef struct {
    int currentFloor;
    int currentDirection;
    int currentPassengers;
} elevator;

// Define the structure for the passenger
typedef struct {
    int destinationFloor;
    int status;
} passenger;

// Function to initialize the elevator and passengers
void initElevator(elevator* elevator) {
    elevator->currentFloor = 0;
    elevator->currentDirection = 1;
    elevator->currentPassengers = 0;
}

void initPassengers(passenger* passengers, int numPassengers) {
    for (int i = 0; i < numPassengers; i++) {
        passengers[i].destinationFloor = rand() % MAX_FLOORS;
        passengers[i].status = 0;
    }
}

// Function to move the elevator to the next floor
void moveElevator(elevator* elevator, int direction) {
    int nextFloor;
    if (direction == 1) {
        nextFloor = elevator->currentFloor + 1;
    } else {
        nextFloor = elevator->currentFloor - 1;
    }
    if (nextFloor >= 0 && nextFloor < MAX_FLOORS) {
        elevator->currentFloor = nextFloor;
        elevator->currentDirection = direction;
    }
}

// Function to handle passengers entering and exiting the elevator
void handlePassengers(elevator* elevator, passenger* passengers, int numPassengers) {
    for (int i = 0; i < numPassengers; i++) {
        if (passengers[i].destinationFloor == elevator->currentFloor && passengers[i].status == 0) {
            elevator->currentPassengers++;
            passengers[i].status = 1;
        } else if (passengers[i].destinationFloor == elevator->currentFloor && passengers[i].status == 1) {
            elevator->currentPassengers--;
            passengers[i].status = 0;
        }
    }
}

// Function to simulate the elevator for a certain number of floors
void simulateElevator(elevator* elevator, passenger* passengers, int numPassengers, int numFloors) {
    for (int i = 0; i < numFloors; i++) {
        moveElevator(elevator, elevator->currentDirection);
        handlePassengers(elevator, passengers, numPassengers);
    }
}

int main() {
    elevator elevator;
    passenger passengers[MAX_PASSENGERS];
    initElevator(&elevator);
    initPassengers(passengers, MAX_PASSENGERS);
    simulateElevator(&elevator, passengers, MAX_PASSENGERS, 10);
    return 0;
}