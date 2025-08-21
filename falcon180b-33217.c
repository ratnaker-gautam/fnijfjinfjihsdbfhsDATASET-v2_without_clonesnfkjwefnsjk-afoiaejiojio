//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 20
#define MAX_PASSENGERS 10
#define MAX_DESTINATIONS 20
#define NUM_ELEVATORS 4

typedef struct {
    int id;
    int currentFloor;
    int destination;
    int numPassengers;
} Elevator;

typedef struct {
    int id;
    int destination;
} Passenger;

Elevator elevators[NUM_ELEVATORS];
Passenger passengers[MAX_PASSENGERS];
int numElevators;
int numPassengers;
int numDestinations;
int elevatorRequests[MAX_DESTINATIONS];

void initialize() {
    srand(time(NULL));

    numElevators = NUM_ELEVATORS;
    numPassengers = MAX_PASSENGERS;
    numDestinations = MAX_DESTINATIONS;

    for (int i = 0; i < numElevators; i++) {
        elevators[i].id = i + 1;
        elevators[i].currentFloor = rand() % MAX_FLOORS + 1;
        elevators[i].destination = 0;
        elevators[i].numPassengers = 0;
    }

    for (int i = 0; i < numDestinations; i++) {
        elevatorRequests[i] = 0;
    }
}

void addPassenger() {
    if (numPassengers >= MAX_PASSENGERS) {
        printf("Sorry, the elevator is full.\n");
        return;
    }

    int id = rand() % MAX_DESTINATIONS + 1;
    int destination = rand() % MAX_FLOORS + 1;

    while (elevatorRequests[id] == 0 || elevators[elevatorRequests[id] - 1].destination!= destination) {
        id = rand() % MAX_DESTINATIONS + 1;
        destination = rand() % MAX_FLOORS + 1;
    }

    elevators[elevatorRequests[id] - 1].destination = destination;
    elevators[elevatorRequests[id] - 1].numPassengers++;

    printf("Passenger %d has requested to go to floor %d.\n", numPassengers + 1, destination);
    numPassengers++;
}

void moveElevator() {
    for (int i = 0; i < numElevators; i++) {
        if (elevators[i].numPassengers > 0) {
            int distance = abs(elevators[i].destination - elevators[i].currentFloor);

            if (distance <= 3) {
                elevators[i].currentFloor = elevators[i].destination;
                elevators[i].numPassengers = 0;
            } else if (distance > 3 && elevators[i].currentFloor < elevators[i].destination) {
                elevators[i].currentFloor++;
            } else if (distance > 3 && elevators[i].currentFloor > elevators[i].destination) {
                elevators[i].currentFloor--;
            }
        }
    }
}

int main() {
    initialize();

    while (1) {
        addPassenger();
        moveElevator();
    }

    return 0;
}