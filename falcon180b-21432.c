//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 2

typedef struct {
    int floor;
    int direction;
    int targetFloor;
    int passengerCount;
    int passengerCapacity;
} Elevator;

Elevator elevators[NUM_ELEVATORS];
int numPassengers[NUM_ELEVATORS];
int numElevatorsOnFloor[NUM_FLOORS];

void initializeElevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].floor = rand() % NUM_FLOORS;
        elevators[i].direction = rand() % 2;
        elevators[i].targetFloor = elevators[i].floor;
        elevators[i].passengerCount = 0;
        elevators[i].passengerCapacity = 4;
    }
}

void printElevatorStatus() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        printf("Elevator %d: Floor %d, Direction %d, Target Floor %d, Passengers %d/%d\n", i + 1, elevators[i].floor, elevators[i].direction, elevators[i].targetFloor, elevators[i].passengerCount, elevators[i].passengerCapacity);
    }
}

void moveElevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        if (elevators[i].direction == 1) {
            elevators[i].floor++;
        } else {
            elevators[i].floor--;
        }
        elevators[i].targetFloor = elevators[i].floor + (elevators[i].direction * 2);
    }
}

void addPassenger(int elevatorNum) {
    if (numPassengers[elevatorNum] < elevators[elevatorNum].passengerCapacity) {
        numPassengers[elevatorNum]++;
        elevators[elevatorNum].passengerCount++;
    }
}

void removePassenger(int elevatorNum) {
    if (numPassengers[elevatorNum] > 0) {
        numPassengers[elevatorNum]--;
        elevators[elevatorNum].passengerCount--;
    }
}

int main() {
    srand(time(NULL));
    initializeElevators();
    while (1) {
        system("clear");
        printElevatorStatus();
        moveElevators();
        printf("\n");
        for (int i = 0; i < NUM_ELEVATORS; i++) {
            for (int j = 0; j < elevators[i].passengerCount; j++) {
                printf("P");
            }
            printf("\n");
        }
        fflush(stdout);
        usleep(100000);
    }
    return 0;
}