//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define MAX_PASSENGERS 10

typedef struct {
    int floor;
    int direction;
} Elevator;

Elevator elevators[NUM_ELEVATORS];

void initializeElevators() {
    for(int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].floor = rand() % NUM_FLOORS;
        elevators[i].direction = (rand() % 2)? -1 : 1;
    }
}

void printElevators() {
    for(int i = 0; i < NUM_ELEVATORS; i++) {
        printf("Elevator %d is on floor %d and moving %s\n", i+1, elevators[i].floor, elevators[i].direction == 1? "up" : "down");
    }
}

void moveElevators() {
    for(int i = 0; i < NUM_ELEVATORS; i++) {
        int newFloor = elevators[i].floor + elevators[i].direction;
        if(newFloor >= 0 && newFloor < NUM_FLOORS) {
            elevators[i].floor = newFloor;
        } else {
            elevators[i].direction = -elevators[i].direction;
        }
    }
}

int main() {
    srand(time(NULL));
    initializeElevators();

    while(true) {
        system("clear");
        printElevators();
        moveElevators();
        printf("\nPress enter to continue...\n");
        getchar();
    }

    return 0;
}