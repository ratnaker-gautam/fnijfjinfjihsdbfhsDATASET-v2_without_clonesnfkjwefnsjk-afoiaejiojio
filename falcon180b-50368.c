//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 1000
#define NUM_ELEVATORS 10
#define MAX_PASSENGERS_PER_ELEVATOR 20

// Elevator struct
typedef struct {
    int currentFloor; // current floor the elevator is on
    int destinationFloor; // floor the elevator is heading towards
    int numPassengers; // number of passengers in the elevator
} Elevator;

// Function prototypes
void initializeElevators(Elevator elevators[]);
void simulateElevators(Elevator elevators[], int numElevators, int numFloors);

int main() {
    srand(time(NULL));
    Elevator elevators[NUM_ELEVATORS];
    initializeElevators(elevators);
    simulateElevators(elevators, NUM_ELEVATORS, NUM_FLOORS);
    return 0;
}

// Initializes the elevators
void initializeElevators(Elevator elevators[]) {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].currentFloor = rand() % NUM_FLOORS;
        elevators[i].destinationFloor = rand() % NUM_FLOORS;
        elevators[i].numPassengers = 0;
    }
}

// Simulates the elevators
void simulateElevators(Elevator elevators[], int numElevators, int numFloors) {
    while (1) {
        for (int i = 0; i < numElevators; i++) {
            if (elevators[i].numPassengers == 0) {
                // Elevator is empty, find a new passenger
                int newPassengerFloor = rand() % numFloors;
                while (newPassengerFloor == elevators[i].currentFloor) {
                    // Avoid picking up a passenger on the same floor
                    newPassengerFloor = rand() % numFloors;
                }
                elevators[i].destinationFloor = newPassengerFloor;
            } else {
                // Elevator has passengers, move to next floor
                int nextFloor = (elevators[i].currentFloor + elevators[i].destinationFloor) / 2;
                if (nextFloor == elevators[i].destinationFloor) {
                    // Elevator has reached its destination
                    elevators[i].numPassengers = 0;
                } else {
                    // Elevator moves to the next floor
                    elevators[i].currentFloor = nextFloor;
                }
            }
        }
    }
}