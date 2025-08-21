//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

// Define the structure for the elevator
typedef struct {
    int floor;
    int capacity;
    int currentCapacity;
    int destinationFloor;
} Elevator;

// Function to move the elevator to the destination floor
void moveElevator(Elevator* elevator, int destinationFloor) {
    // Check if the destination floor is within the elevator's range
    if (destinationFloor < elevator->floor || destinationFloor > elevator->floor + elevator->capacity) {
        printf("Destination floor out of range\n");
        return;
    }

    // Check if the elevator is at the destination floor
    if (destinationFloor == elevator->floor) {
        printf("Elevator already at destination floor\n");
        return;
    }

    // Move the elevator to the destination floor
    elevator->floor = destinationFloor;
    elevator->currentCapacity = 0;
}

// Function to add passengers to the elevator
void addPassengers(Elevator* elevator, int numPassengers) {
    // Check if there is space for the passengers in the elevator
    if (numPassengers > elevator->capacity - elevator->currentCapacity) {
        printf("Not enough space in the elevator\n");
        return;
    }

    // Add the passengers to the elevator
    for (int i = 0; i < numPassengers; i++) {
        elevator->currentCapacity++;
    }
}

// Function to remove passengers from the elevator
void removePassengers(Elevator* elevator, int numPassengers) {
    // Check if there are passengers to remove from the elevator
    if (numPassengers <= 0) {
        printf("No passengers to remove\n");
        return;
    }

    // Remove the passengers from the elevator
    elevator->currentCapacity -= numPassengers;
}

// Function to print the elevator's current status
void printStatus(Elevator* elevator) {
    printf("Elevator at floor %d with %d passengers\n", elevator->floor, elevator->currentCapacity);
}

int main() {
    Elevator elevator;
    elevator.floor = 1;
    elevator.capacity = 4;
    elevator.currentCapacity = 0;
    elevator.destinationFloor = 3;

    moveElevator(&elevator, elevator.destinationFloor);
    addPassengers(&elevator, 2);
    removePassengers(&elevator, 1);
    printStatus(&elevator);

    return 0;
}