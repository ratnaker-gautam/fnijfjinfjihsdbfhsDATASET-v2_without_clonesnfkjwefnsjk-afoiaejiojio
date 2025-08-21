//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define MAX_PASSENGERS 10
#define MAX_DESTINATIONS 10

typedef struct {
    int floor;
    int destination;
} Passenger;

typedef struct {
    int currentFloor;
    int destination;
    int numPassengers;
} Elevator;

Elevator elevators[NUM_ELEVATORS];

void initializeElevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].currentFloor = 0;
        elevators[i].destination = 0;
        elevators[i].numPassengers = 0;
    }
}

void addPassenger(int elevatorId, int floor, int destination) {
    if (elevators[elevatorId].numPassengers < MAX_PASSENGERS) {
        elevators[elevatorId].numPassengers++;
        elevators[elevatorId].destination = destination;
        elevators[elevatorId].currentFloor = floor;
    } else {
        printf("Elevator is full.\n");
    }
}

void movePassengers() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        if (elevators[i].numPassengers > 0) {
            int direction = elevators[i].destination > elevators[i].currentFloor? 1 : -1;
            elevators[i].currentFloor += direction;
            if (elevators[i].currentFloor == elevators[i].destination) {
                elevators[i].numPassengers = 0;
                elevators[i].destination = 0;
            }
        }
    }
}

void printElevatorStatus() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        if (elevators[i].numPassengers > 0) {
            printf("Elevator %d: %d passengers going to floor %d\n", i+1, elevators[i].numPassengers, elevators[i].destination);
        }
    }
}

int main() {
    srand(time(NULL));
    initializeElevators();
    int numPassengers = rand() % MAX_PASSENGERS + 1;
    int elevatorId = rand() % NUM_ELEVATORS;
    int floor = rand() % NUM_FLOORS;
    int destination = rand() % NUM_FLOORS;
    addPassenger(elevatorId, floor, destination);
    movePassengers();
    printElevatorStatus();
    return 0;
}