//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define MAX_PASSENGERS 10

enum DIRECTION {
    UP,
    DOWN
};

struct elevator {
    int floor;
    enum DIRECTION direction;
    int passengers;
};

int main() {
    struct elevator elevators[NUM_ELEVATORS];
    int passengers[NUM_ELEVATORS];
    int requests[NUM_FLOORS];

    srand(time(NULL));

    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].floor = rand() % NUM_FLOORS;
        elevators[i].direction = rand() % 2 == 0? UP : DOWN;
        elevators[i].passengers = 0;
    }

    for (int i = 0; i < NUM_FLOORS; i++) {
        requests[i] = rand() % NUM_ELEVATORS;
    }

    while (1) {
        for (int i = 0; i < NUM_ELEVATORS; i++) {
            elevators[i].passengers = 0;
        }

        for (int i = 0; i < NUM_FLOORS; i++) {
            if (requests[i]!= -1) {
                elevators[requests[i]].passengers += rand() % MAX_PASSENGERS;
            }
        }

        for (int i = 0; i < NUM_ELEVATORS; i++) {
            printf("Elevator %d is at floor %d with %d passengers\n", i + 1, elevators[i].floor, elevators[i].passengers);
        }

        for (int i = 0; i < NUM_ELEVATORS; i++) {
            if (elevators[i].passengers > 0) {
                if (elevators[i].direction == UP) {
                    elevators[i].floor++;
                } else {
                    elevators[i].floor--;
                }
            }
        }

        for (int i = 0; i < NUM_ELEVATORS; i++) {
            if (elevators[i].passengers == 0) {
                requests[elevators[i].floor] = -1;
            }
        }

        for (int i = 0; i < NUM_FLOORS; i++) {
            if (requests[i]!= -1) {
                elevators[requests[i]].direction = rand() % 2 == 0? UP : DOWN;
            }
        }

        printf("\n");
    }

    return 0;
}