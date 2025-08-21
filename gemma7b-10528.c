//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 5
#define MAX_PASSENGERS 10

typedef struct Passenger {
    char name[20];
    int floor;
    int destination;
} Passenger;

void simulate_elevator(Passenger passengers[]) {
    int currentFloor = 1;
    int destinationFloor;
    int numPassengers = 0;

    // Randomly assign passengers
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        passengers[i].name[0] = 'A' + i;
        passengers[i].floor = rand() % NUM_FLOORS + 1;
        passengers[i].destination = rand() % NUM_FLOORS + 1;
    }

    // Calculate the destination floor for each passenger
    for (int i = 0; i < numPassengers; i++) {
        destinationFloor = passengers[i].destination - currentFloor;
        printf("%s is going to floor %d. ", passengers[i].name, destinationFloor);
    }

    // Move the elevator to the destination floor
    for (int i = 0; i < destinationFloor; i++) {
        currentFloor++;
        printf("The elevator is moving to floor %d. ", currentFloor);
    }

    // Let passengers leave the elevator
    for (int i = 0; i < numPassengers; i++) {
        if (currentFloor == passengers[i].destination) {
            printf("%s has left the elevator. ", passengers[i].name);
            passengers[i].floor = 0;
        }
    }

    // Print the final floor
    printf("The elevator is at floor %d. ", currentFloor);
}

int main() {
    Passenger passengers[MAX_PASSENGERS];

    simulate_elevator(passengers);

    return 0;
}