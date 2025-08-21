//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

#define MAX_FLOORS 10

typedef struct {
    int floor;
    int direction;
    int doorStatus;
} Elevator;

Elevator elevators[MAX_FLOORS];

int main() {
    int floors[MAX_FLOORS];
    int floorCount = 0;
    int currentFloor = 0;
    int requests[MAX_FLOORS];
    int requestCount = 0;

    for (int i = 0; i < MAX_FLOORS; i++) {
        elevators[i].floor = i;
        elevators[i].direction = 0;
        elevators[i].doorStatus = 0;
    }

    while (floorCount < MAX_FLOORS) {
        printf("Current floor: %d\n", currentFloor);

        for (int i = 0; i < requestCount; i++) {
            if (elevators[requests[i]].floor == currentFloor) {
                if (elevators[requests[i]].doorStatus == 0) {
                    elevators[requests[i]].direction = 1;
                    elevators[requests[i]].doorStatus = 1;
                } else if (elevators[requests[i]].direction == 1) {
                    elevators[requests[i]].direction = 0;
                    elevators[requests[i]].doorStatus = 0;
                }
            }
        }

        for (int i = 0; i < MAX_FLOORS; i++) {
            if (elevators[i].floor == currentFloor && elevators[i].direction == 1) {
                if (elevators[i].doorStatus == 1) {
                    elevators[i].direction = 0;
                    elevators[i].doorStatus = 0;
                    currentFloor++;
                    floorCount++;
                }
            } else if (elevators[i].floor == currentFloor && elevators[i].direction == 0) {
                if (elevators[i].doorStatus == 1) {
                    elevators[i].direction = 1;
                    elevators[i].doorStatus = 0;
                }
            }
        }

        for (int i = 0; i < requestCount; i++) {
            if (elevators[requests[i]].floor == currentFloor) {
                requests[i] = i;
            } else {
                requestCount--;
            }
        }

        if (currentFloor >= MAX_FLOORS) {
            currentFloor = 0;
        }
    }

    return 0;
}