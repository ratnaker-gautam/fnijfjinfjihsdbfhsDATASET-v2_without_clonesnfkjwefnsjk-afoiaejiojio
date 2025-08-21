//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>

#define MAX_FLOORS 10
#define MAX_REQUESTS 20

typedef struct {
    int currentFloor;
    int requestedFloors[MAX_REQUESTS];
    int requestCount;
    bool isMovingUp;
} Elevator;

void initializeElevator(Elevator *elevator) {
    elevator->currentFloor = 0;
    elevator->requestCount = 0;
    elevator->isMovingUp = true;
    for (int i = 0; i < MAX_REQUESTS; i++) {
        elevator->requestedFloors[i] = -1;
    }
}

void addRequest(Elevator *elevator, int floor) {
    if (elevator->requestCount < MAX_REQUESTS && floor >= 0 && floor < MAX_FLOORS) {
        elevator->requestedFloors[elevator->requestCount++] = floor;
        printf("Request added for floor %d\n", floor);
    } else {
        printf("Failed to add request for floor %d\n", floor);
    }
}

void moveElevator(Elevator *elevator) {
    int targetFloor;
    
    while (elevator->requestCount > 0) {
        if (elevator->isMovingUp) {
            targetFloor = MAX_FLOORS;
            for (int i = 0; i < elevator->requestCount; i++) {
                if (elevator->requestedFloors[i] > elevator->currentFloor &&
                    elevator->requestedFloors[i] < targetFloor) {
                    targetFloor = elevator->requestedFloors[i];
                }
            }
            if (targetFloor < MAX_FLOORS) {
                elevator->currentFloor = targetFloor;
                printf("Moving up to floor %d\n", elevator->currentFloor);
                sleep(1);
            }
        } else {
            targetFloor = -1;
            for (int i = 0; i < elevator->requestCount; i++) {
                if (elevator->requestedFloors[i] < elevator->currentFloor &&
                    elevator->requestedFloors[i] > targetFloor) {
                    targetFloor = elevator->requestedFloors[i];
                }
            }
            if (targetFloor > -1) {
                elevator->currentFloor = targetFloor;
                printf("Moving down to floor %d\n", elevator->currentFloor);
                sleep(1);
            }
        }

        for (int i = 0; i < elevator->requestCount; i++) {
            if (elevator->requestedFloors[i] == elevator->currentFloor) {
                printf("Stopping at floor %d\n", elevator->currentFloor);
                elevator->requestedFloors[i] = -1;
                elevator->requestCount--;
            }
        }

        if (elevator->isMovingUp && targetFloor == MAX_FLOORS) {
            elevator->isMovingUp = false; // Change direction
        } else if (!elevator->isMovingUp && targetFloor == 0) {
            elevator->isMovingUp = true; // Change direction
        }
    }

    printf("All requests serviced. Elevator is idle at floor %d\n", elevator->currentFloor);
}

int main() {
    Elevator myElevator;
    initializeElevator(&myElevator);

    int choice;
    do {
        printf("\nElevator Simulation Menu\n");
        printf("1. Request a floor (0 to 9)\n");
        printf("2. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            int floor;
            printf("Enter the floor number (0 to 9) you want to go to: ");
            scanf("%d", &floor);
            addRequest(&myElevator, floor);
            moveElevator(&myElevator);
        } else if (choice == 2) {
            printf("Exiting the simulation.\n");
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 2);

    return 0;
}