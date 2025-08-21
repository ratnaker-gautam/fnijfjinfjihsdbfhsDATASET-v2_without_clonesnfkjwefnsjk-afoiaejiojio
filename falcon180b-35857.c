//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define MAX_PASSENGERS 10
#define MAX_DESTINATIONS 10

typedef struct {
    int floor;
    int direction;
    int passengers;
} elevator;

typedef struct {
    int destination;
    int waiting;
} passenger;

elevator elevators[NUM_ELEVATORS];
passenger passengers[MAX_PASSENGERS];

int main() {
    srand(time(0));
    int i, j;
    for (i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].floor = rand() % NUM_FLOORS + 1;
        elevators[i].direction = 0;
        elevators[i].passengers = 0;
    }
    for (i = 0; i < MAX_PASSENGERS; i++) {
        passengers[i].destination = rand() % NUM_FLOORS + 1;
        passengers[i].waiting = 0;
    }
    while (1) {
        for (i = 0; i < NUM_ELEVATORS; i++) {
            if (elevators[i].passengers == 0) {
                for (j = 0; j < MAX_PASSENGERS; j++) {
                    if (passengers[j].destination == elevators[i].floor && passengers[j].waiting == 0) {
                        elevators[i].passengers++;
                        passengers[j].waiting = 1;
                        break;
                    }
                }
            }
            else {
                for (j = 0; j < MAX_PASSENGERS; j++) {
                    if (passengers[j].destination == elevators[i].floor && passengers[j].waiting == 0) {
                        elevators[i].passengers++;
                        passengers[j].waiting = 1;
                        break;
                    }
                }
            }
        }
        for (i = 0; i < NUM_ELEVATORS; i++) {
            if (elevators[i].passengers > 0) {
                if (elevators[i].direction == 0) {
                    elevators[i].floor++;
                }
                else {
                    elevators[i].floor--;
                }
                for (j = 0; j < MAX_PASSENGERS; j++) {
                    if (passengers[j].destination == elevators[i].floor && passengers[j].waiting == 0) {
                        elevators[i].passengers--;
                        passengers[j].waiting = 0;
                        break;
                    }
                }
            }
        }
        for (i = 0; i < MAX_PASSENGERS; i++) {
            if (passengers[i].waiting == 1) {
                printf("Passenger %d is waiting for elevator\n", i);
            }
        }
        for (i = 0; i < NUM_ELEVATORS; i++) {
            if (elevators[i].passengers > 0) {
                printf("Elevator %d is on floor %d with %d passengers\n", i, elevators[i].floor, elevators[i].passengers);
            }
        }
        sleep(1);
    }
    return 0;
}