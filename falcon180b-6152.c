//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 10
#define MAX_PASSENGERS 20

typedef struct {
    int currentFloor;
    int destinationFloor;
    int direction;
} Passenger;

void initializePassengers(Passenger passengers[], int numPassengers) {
    for (int i = 0; i < numPassengers; i++) {
        passengers[i].currentFloor = rand() % MAX_FLOORS;
        passengers[i].destinationFloor = rand() % MAX_FLOORS;
        passengers[i].direction = rand() % 2;
    }
}

void printPassengers(Passenger passengers[], int numPassengers) {
    for (int i = 0; i < numPassengers; i++) {
        printf("Passenger %d: Current floor: %d, Destination floor: %d, Direction: %d\n", i+1, passengers[i].currentFloor, passengers[i].destinationFloor, passengers[i].direction);
    }
}

void simulateElevator(Passenger passengers[], int numPassengers) {
    int elevatorCurrentFloor = 0;
    int elevatorDirection = 1;

    printf("Simulating elevator...\n");
    while (1) {
        for (int i = 0; i < numPassengers; i++) {
            if (passengers[i].currentFloor == elevatorCurrentFloor && passengers[i].direction == elevatorDirection) {
                printf("Passenger %d enters the elevator.\n", i+1);
                passengers[i].currentFloor = 0;
            } else if (passengers[i].currentFloor == elevatorCurrentFloor && passengers[i].direction!= elevatorDirection) {
                printf("Passenger %d exits the elevator.\n", i+1);
                passengers[i].currentFloor = passengers[i].destinationFloor;
            }
        }

        elevatorCurrentFloor += elevatorDirection;
        if (elevatorCurrentFloor >= MAX_FLOORS) {
            elevatorCurrentFloor = 0;
            elevatorDirection =!elevatorDirection;
        } else if (elevatorCurrentFloor <= 0) {
            elevatorCurrentFloor = MAX_FLOORS - 1;
            elevatorDirection =!elevatorDirection;
        }

        printf("Elevator current floor: %d, direction: %d\n", elevatorCurrentFloor, elevatorDirection);
        usleep(1000000); // Sleep for 1 second
    }
}

int main() {
    srand(time(NULL));

    Passenger passengers[MAX_PASSENGERS];
    int numPassengers = rand() % MAX_PASSENGERS;

    initializePassengers(passengers, numPassengers);
    printPassengers(passengers, numPassengers);

    simulateElevator(passengers, numPassengers);

    return 0;
}