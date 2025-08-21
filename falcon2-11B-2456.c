//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

// Define constants for maximum floor count and number of floors
#define MAX_FLOORS 10
#define NUM_FLOORS 5

// Define data structure to hold elevator information
typedef struct {
    int currentFloor;
    int destinationFloor;
    int passengers;
    int capacity;
} elevator;

// Function to print elevator information
void printElevator(elevator* e) {
    printf("Current Floor: %d\n", e->currentFloor);
    printf("Destination Floor: %d\n", e->destinationFloor);
    printf("Passengers: %d\n", e->passengers);
    printf("Capacity: %d\n", e->capacity);
}

// Function to move elevator up
void moveUp(elevator* e) {
    if (e->currentFloor < MAX_FLOORS) {
        e->currentFloor++;
    } else {
        printf("Elevator cannot move up any further.\n");
    }
}

// Function to move elevator down
void moveDown(elevator* e) {
    if (e->currentFloor > 0) {
        e->currentFloor--;
    } else {
        printf("Elevator cannot move down any further.\n");
    }
}

// Function to add passengers to elevator
void addPassengers(elevator* e, int numPassengers) {
    if (numPassengers <= e->capacity) {
        e->passengers += numPassengers;
    } else {
        printf("Elevator is already full.\n");
    }
}

// Function to remove passengers from elevator
void removePassengers(elevator* e, int numPassengers) {
    if (numPassengers <= e->passengers) {
        e->passengers -= numPassengers;
    } else {
        printf("Elevator does not have enough passengers to remove.\n");
    }
}

// Function to simulate elevator operation
void elevatorSimulation() {
    elevator e1, e2, e3;
    e1.currentFloor = 0;
    e1.destinationFloor = 5;
    e1.passengers = 0;
    e1.capacity = 2;

    e2.currentFloor = 2;
    e2.destinationFloor = 4;
    e2.passengers = 1;
    e2.capacity = 2;

    e3.currentFloor = 4;
    e3.destinationFloor = 2;
    e3.passengers = 2;
    e3.capacity = 2;

    while (1) {
        if (e1.currentFloor == e1.destinationFloor) {
            if (e1.passengers > 0) {
                printf("Elevator 1 arrives at destination floor.\n");
                addPassengers(&e1, 1);
            } else {
                printf("Elevator 1 arrives at destination floor.\n");
                removePassengers(&e1, 1);
            }
        } else if (e2.currentFloor == e2.destinationFloor) {
            if (e2.passengers > 0) {
                printf("Elevator 2 arrives at destination floor.\n");
                addPassengers(&e2, 1);
            } else {
                printf("Elevator 2 arrives at destination floor.\n");
                removePassengers(&e2, 1);
            }
        } else if (e3.currentFloor == e3.destinationFloor) {
            if (e3.passengers > 0) {
                printf("Elevator 3 arrives at destination floor.\n");
                addPassengers(&e3, 1);
            } else {
                printf("Elevator 3 arrives at destination floor.\n");
                removePassengers(&e3, 1);
            }
        } else {
            if (e1.currentFloor < MAX_FLOORS && e2.currentFloor < MAX_FLOORS && e3.currentFloor < MAX_FLOORS) {
                if (e1.currentFloor < e2.currentFloor && e1.currentFloor < e3.currentFloor) {
                    printf("Elevator 1 moves down.\n");
                    moveDown(&e1);
                } else if (e2.currentFloor < e1.currentFloor && e2.currentFloor < e3.currentFloor) {
                    printf("Elevator 2 moves down.\n");
                    moveDown(&e2);
                } else if (e3.currentFloor < e1.currentFloor && e3.currentFloor < e2.currentFloor) {
                    printf("Elevator 3 moves down.\n");
                    moveDown(&e3);
                } else {
                    printf("Elevator 1 moves up.\n");
                    moveUp(&e1);
                }
            }
        }
    }
}

int main() {
    elevatorSimulation();
    return 0;
}