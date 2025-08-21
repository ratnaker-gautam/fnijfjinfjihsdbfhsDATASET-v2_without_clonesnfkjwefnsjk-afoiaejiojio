//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 20
#define NUM_PASSENGERS 50
#define MAX_WAIT_TIME 30

typedef struct {
    int floor;
    int direction;
    int waitTime;
} Passenger;

void initPassengers(Passenger passengers[]) {
    for (int i = 0; i < NUM_PASSENGERS; i++) {
        passengers[i].floor = rand() % NUM_FLOORS;
        passengers[i].direction = rand() % 2;
        passengers[i].waitTime = rand() % MAX_WAIT_TIME;
    }
}

void printPassengers(Passenger passengers[]) {
    for (int i = 0; i < NUM_PASSENGERS; i++) {
        printf("Passenger %d is on floor %d and has been waiting for %d seconds.\n", i, passengers[i].floor, passengers[i].waitTime);
    }
}

int main() {
    srand(time(NULL));

    Passenger passengers[NUM_PASSENGERS];
    initPassengers(passengers);

    int currentFloor = 0;
    int currentWaitTime = 0;

    while (currentWaitTime < MAX_WAIT_TIME) {
        for (int i = 0; i < NUM_PASSENGERS; i++) {
            if (passengers[i].floor == currentFloor) {
                if (passengers[i].direction == 0) {
                    printf("The elevator is going up.\n");
                    currentFloor++;
                } else {
                    printf("The elevator is going down.\n");
                    currentFloor--;
                }
                passengers[i].waitTime += abs(currentFloor - passengers[i].floor);
            } else if (passengers[i].floor > currentFloor && passengers[i].direction == 0) {
                printf("The elevator is going up.\n");
                currentFloor++;
            } else if (passengers[i].floor < currentFloor && passengers[i].direction == 1) {
                printf("The elevator is going down.\n");
                currentFloor--;
            }
        }
        currentWaitTime += 1;
    }

    printPassengers(passengers);

    return 0;
}