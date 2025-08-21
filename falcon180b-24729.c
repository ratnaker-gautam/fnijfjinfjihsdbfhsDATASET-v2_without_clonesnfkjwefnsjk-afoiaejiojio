//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_PASSENGERS 20
#define MAX_WAIT_TIME 10
#define MAX_TRAVEL_TIME 20

struct Passenger {
    int floor;
    int destination;
    int waitTime;
    int travelTime;
};

void initPassengers(struct Passenger passengers[NUM_PASSENGERS]) {
    for (int i = 0; i < NUM_PASSENGERS; i++) {
        passengers[i].floor = rand() % NUM_FLOORS + 1;
        passengers[i].destination = rand() % NUM_FLOORS + 1;
        passengers[i].waitTime = rand() % MAX_WAIT_TIME + 1;
        passengers[i].travelTime = rand() % MAX_TRAVEL_TIME + 1;
    }
}

void printPassenger(struct Passenger passenger) {
    printf("Passenger %d is on floor %d and wants to go to floor %d.\n", passenger.destination, passenger.floor, passenger.destination);
    printf("Their wait time is %d seconds and their travel time is %d seconds.\n", passenger.waitTime, passenger.travelTime);
}

void simulateElevator(struct Passenger passengers[NUM_PASSENGERS]) {
    int currentFloor = 1;
    int currentWaitTime = 0;
    int currentTravelTime = 0;

    while (currentFloor!= 0) {
        for (int i = 0; i < NUM_PASSENGERS; i++) {
            if (passengers[i].floor == currentFloor && passengers[i].waitTime <= currentWaitTime) {
                currentWaitTime = passengers[i].waitTime;
                printf("The elevator stops at floor %d to pick up passenger %d.\n", currentFloor, passengers[i].destination);
            }
        }

        for (int i = 0; i < NUM_PASSENGERS; i++) {
            if (passengers[i].floor == currentFloor && passengers[i].waitTime + passengers[i].travelTime <= currentTravelTime) {
                currentTravelTime = passengers[i].waitTime + passengers[i].travelTime;
                printf("The elevator takes passenger %d from floor %d to floor %d.\n", passengers[i].destination, currentFloor, passengers[i].destination);
            }
        }

        currentFloor++;
    }
}

int main() {
    srand(time(NULL));
    struct Passenger passengers[NUM_PASSENGERS];
    initPassengers(passengers);

    printf("The elevator starts at floor 1.\n");
    simulateElevator(passengers);

    return 0;
}