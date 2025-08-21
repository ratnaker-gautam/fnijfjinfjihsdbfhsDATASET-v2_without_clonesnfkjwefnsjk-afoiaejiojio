//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>

#define MAX_FLOORS 10
#define MAX_ELEVATORS 2

typedef struct {
    int currentFloor;
    bool doorsOpen;
} Elevator;

void initializeElevators(Elevator elevators[], int count) {
    for (int i = 0; i < count; i++) {
        elevators[i].currentFloor = 0;
        elevators[i].doorsOpen = false;
    }
}

void callElevator(Elevator elevators[], int elevatorCount, int requestedFloor) {
    int chosenElevator = -1;
    int minDistance = MAX_FLOORS; // A large number to find the closest elevator

    // Find the closest elevator
    for (int i = 0; i < elevatorCount; i++) {
        int distance = abs(elevators[i].currentFloor - requestedFloor);
        if (distance < minDistance) {
            minDistance = distance;
            chosenElevator = i;
        }
    }

    if (chosenElevator != -1) {
        printf("Elevator %d is on the way to floor %d...\n", chosenElevator + 1, requestedFloor);
        elevators[chosenElevator].doorsOpen = false; // Close doors on movement
        moveElevator(&elevators[chosenElevator], requestedFloor);
    } else {
        printf("No available elevators at the moment.\n");
    }
}

void moveElevator(Elevator *elevator, int targetFloor) {
    while (elevator->currentFloor != targetFloor) {
        if (elevator->currentFloor < targetFloor) {
            elevator->currentFloor++;
            printf("Elevator moving up. Current floor: %d\n", elevator->currentFloor);
        } else {
            elevator->currentFloor--;
            printf("Elevator moving down. Current floor: %d\n", elevator->currentFloor);
        }
        sleep(1); // Simulate time taken to move
    }
    openDoors(elevator);
}

void openDoors(Elevator *elevator) {
    elevator->doorsOpen = true;
    printf("Elevator has arrived at floor %d. Doors opening...\n", elevator->currentFloor);
    sleep(2); // Simulate doors opening time
    closeDoors(elevator);
}

void closeDoors(Elevator *elevator) {
    elevator->doorsOpen = false;
    printf("Doors closing...\n");
    sleep(2); // Simulate doors closing time
}

int main() {
    Elevator elevators[MAX_ELEVATORS];
    initializeElevators(elevators, MAX_ELEVATORS);

    int floorRequest;

    while (true) {
        printf("\nEnter the floor number (0 to %d) to call the elevator (or -1 to exit): ", MAX_FLOORS - 1);
        scanf("%d", &floorRequest);

        if (floorRequest == -1) {
            printf("Exiting the elevator simulation. Goodbye!\n");
            break;
        }

        if (floorRequest < 0 || floorRequest >= MAX_FLOORS) {
            printf("Invalid floor request. Please try again.\n");
        } else {
            callElevator(elevators, MAX_ELEVATORS, floorRequest);
        }
    }

    return 0;
}