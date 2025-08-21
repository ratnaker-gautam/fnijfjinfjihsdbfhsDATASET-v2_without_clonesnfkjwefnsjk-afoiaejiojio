//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of floors and elevators
#define MAX_FLOORS 10
#define MAX_ELEVATORS 3

// Define the elevator structure
typedef struct {
    int currentFloor;
    int destinationFloor;
    int status;
} elevator;

// Define the floor structure
typedef struct {
    int floorNumber;
    int upRequest;
    int downRequest;
} floor;

// Define the global variables
elevator elevators[MAX_ELEVATORS];
floor floors[MAX_FLOORS];

// Define the elevator movement functions
void elevatorMoveUp(int elevatorNumber) {
    if (elevators[elevatorNumber].currentFloor < elevators[elevatorNumber].destinationFloor) {
        elevators[elevatorNumber].currentFloor++;
    } else {
        elevators[elevatorNumber].status = 0;
    }
}

void elevatorMoveDown(int elevatorNumber) {
    if (elevators[elevatorNumber].currentFloor > elevators[elevatorNumber].destinationFloor) {
        elevators[elevatorNumber].currentFloor--;
    } else {
        elevators[elevatorNumber].status = 0;
    }
}

// Define the floor request functions
void requestUp(int floorNumber) {
    floors[floorNumber].upRequest = 1;
}

void requestDown(int floorNumber) {
    floors[floorNumber].downRequest = 1;
}

// Define the main function
int main() {
    // Initialize the elevator positions
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        elevators[i].currentFloor = 0;
        elevators[i].destinationFloor = 0;
        elevators[i].status = 0;
    }

    // Initialize the floor requests
    for (int i = 0; i < MAX_FLOORS; i++) {
        floors[i].floorNumber = i;
        floors[i].upRequest = 0;
        floors[i].downRequest = 0;
    }

    // Simulate the elevator movements
    while (1) {
        for (int i = 0; i < MAX_ELEVATORS; i++) {
            if (elevators[i].status == 1) {
                if (elevators[i].currentFloor < elevators[i].destinationFloor) {
                    elevatorMoveUp(i);
                } else if (elevators[i].currentFloor > elevators[i].destinationFloor) {
                    elevatorMoveDown(i);
                } else {
                    elevators[i].status = 0;
                }
            }
        }

        // Check for floor requests
        for (int i = 0; i < MAX_FLOORS; i++) {
            if (floors[i].upRequest == 1) {
                requestUp(i);
            } else if (floors[i].downRequest == 1) {
                requestDown(i);
            }
        }

        // Sleep for 100 milliseconds
        sleep(1);
    }

    return 0;
}