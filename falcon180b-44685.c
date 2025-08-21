//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 10
#define MAX_PASSENGERS 20
#define MAX_ELEVATORS 4

// Elevator structure
typedef struct {
    int currentFloor;
    int destinationFloor;
    int numPassengers;
} Elevator;

// Building structure
typedef struct {
    int numElevators;
    Elevator elevators[MAX_ELEVATORS];
} Building;

// Initialize building with specified number of elevators
void initBuilding(Building *b, int numElevators) {
    b->numElevators = numElevators;
    for (int i = 0; i < numElevators; i++) {
        b->elevators[i].currentFloor = 0;
        b->elevators[i].destinationFloor = 0;
        b->elevators[i].numPassengers = 0;
    }
}

// Print elevator details
void printElevator(Elevator e) {
    printf("Elevator %d: Current Floor - %d, Destination Floor - %d, Passengers - %d\n", e.currentFloor, e.destinationFloor, e.numPassengers);
}

// Print building details
void printBuilding(Building b) {
    printf("Building with %d elevators:\n", b.numElevators);
    for (int i = 0; i < b.numElevators; i++) {
        printElevator(b.elevators[i]);
    }
}

// Move elevator to specified floor
void moveElevator(Building *b, int elevatorNumber, int floor) {
    b->elevators[elevatorNumber].currentFloor = floor;
}

// Add passenger to elevator
void addPassenger(Building *b, int elevatorNumber) {
    b->elevators[elevatorNumber].numPassengers++;
}

// Remove passenger from elevator
void removePassenger(Building *b, int elevatorNumber) {
    b->elevators[elevatorNumber].numPassengers--;
}

// Elevator goes to specified floor and picks up passengers
void elevatorTask(Building *b, int elevatorNumber) {
    int currentFloor = b->elevators[elevatorNumber].currentFloor;
    int destinationFloor = b->elevators[elevatorNumber].destinationFloor;
    int numPassengers = b->elevators[elevatorNumber].numPassengers;

    printf("Elevator %d moving from %d to %d with %d passengers...\n", elevatorNumber, currentFloor, destinationFloor, numPassengers);

    if (currentFloor == destinationFloor) {
        printf("Elevator %d has reached its destination - %d\n", elevatorNumber, destinationFloor);
    } else if (currentFloor < destinationFloor) {
        currentFloor++;
    } else {
        currentFloor--;
    }

    b->elevators[elevatorNumber].currentFloor = currentFloor;
}

// Main function
int main() {
    srand(time(NULL));

    Building b;
    initBuilding(&b, 2);

    int numPassengers = rand() % MAX_PASSENGERS;

    for (int i = 0; i < numPassengers; i++) {
        int elevatorNumber = rand() % b.numElevators;
        int floor = rand() % MAX_FLOORS;

        addPassenger(&b, elevatorNumber);
        moveElevator(&b, elevatorNumber, floor);
        elevatorTask(&b, elevatorNumber);
    }

    return 0;
}