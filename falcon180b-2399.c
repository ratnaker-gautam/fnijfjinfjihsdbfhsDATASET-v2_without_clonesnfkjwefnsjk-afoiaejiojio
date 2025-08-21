//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_WAIT_TIME 5

typedef struct {
    int roadID;
    int destination;
    int waitTime;
} Car;

Car cars[MAX_CARS];
int numCars;

int roadStatus[MAX_ROADS];

void initialize() {
    srand(time(NULL));
    numCars = rand() % MAX_CARS + 1;
    for (int i = 0; i < numCars; i++) {
        cars[i].roadID = rand() % MAX_ROADS;
        cars[i].destination = rand() % MAX_ROADS;
        cars[i].waitTime = rand() % MAX_WAIT_TIME + 1;
    }
}

void printCars() {
    for (int i = 0; i < numCars; i++) {
        printf("Car %d: Road %d -> %d, Wait Time: %d\n", i + 1, cars[i].roadID, cars[i].destination, cars[i].waitTime);
    }
}

void moveCars() {
    for (int i = 0; i < numCars; i++) {
        int roadID = cars[i].roadID;
        int destination = cars[i].destination;
        int waitTime = cars[i].waitTime;

        if (roadStatus[roadID] == 1) {
            roadStatus[roadID] = 0;

            if (roadID == destination) {
                printf("Car %d reached destination.\n", i + 1);
                roadStatus[roadID] = 1;
            } else {
                printf("Car %d moved to road %d.\n", i + 1, destination);
                roadStatus[destination] = 1;
            }

            cars[i].roadID = destination;
        } else {
            waitTime--;
            if (waitTime == 0) {
                roadStatus[roadID] = 1;
                printf("Car %d moved to road %d.\n", i + 1, destination);
                roadStatus[destination] = 1;
                cars[i].roadID = destination;
            }
        }
    }
}

int main() {
    initialize();
    printCars();

    while (1) {
        moveCars();
        printf("\n");
        for (int i = 0; i < MAX_ROADS; i++) {
            if (roadStatus[i] == 1) {
                printf("Road %d is clear.\n", i + 1);
            } else {
                printf("Road %d is blocked.\n", i + 1);
            }
        }
    }

    return 0;
}