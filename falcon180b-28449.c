//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_FLOORS 20
#define NUM_ELEVATORS 4

typedef struct {
    int floor;
    int direction;
    int speed;
    int capacity;
    int num_passengers;
} Elevator;

Elevator elevators[NUM_ELEVATORS];
int num_elevators = NUM_ELEVATORS;
int num_floors = NUM_FLOORS;

int main() {
    srand(time(NULL));
    int i, j;
    for (i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].floor = rand() % num_floors;
        elevators[i].direction = rand() % 2;
        elevators[i].speed = rand() % 3 + 1;
        elevators[i].capacity = rand() % 10 + 1;
        elevators[i].num_passengers = 0;
    }

    while (1) {
        for (i = 0; i < num_elevators; i++) {
            if (elevators[i].num_passengers == 0) {
                for (j = 0; j < num_floors; j++) {
                    if (elevators[i].floor == j) {
                        if (elevators[i].direction == 0) {
                            elevators[i].floor += elevators[i].speed;
                        } else {
                            elevators[i].floor -= elevators[i].speed;
                        }
                    }
                }
            } else {
                for (j = 0; j < num_floors; j++) {
                    if (elevators[i].floor == j) {
                        if (elevators[i].direction == 0) {
                            elevators[i].floor += elevators[i].speed;
                        } else {
                            elevators[i].floor -= elevators[i].speed;
                        }
                    }
                }
            }
        }
        for (i = 0; i < num_elevators; i++) {
            printf("Elevator %d is on floor %d, moving %s with %d passengers.\n", i+1, elevators[i].floor, elevators[i].direction == 0? "up" : "down", elevators[i].num_passengers);
        }
        sleep(1);
    }

    return 0;
}