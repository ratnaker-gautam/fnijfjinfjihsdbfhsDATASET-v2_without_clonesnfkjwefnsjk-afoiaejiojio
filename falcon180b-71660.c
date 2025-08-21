//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3

typedef struct {
    int current_floor;
    int destination_floor;
    int direction;
} Elevator;

Elevator elevators[NUM_ELEVATORS];
int floor_requests[NUM_ELEVATORS];
int num_floor_requests;
int current_time;

void initialize_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = 1;
        elevators[i].destination_floor = 0;
        elevators[i].direction = 1;
    }
}

void add_floor_request(int elevator_num, int floor) {
    if (num_floor_requests >= NUM_ELEVATORS) {
        printf("Sorry, too many floor requests.\n");
        return;
    }
    floor_requests[num_floor_requests] = floor;
    num_floor_requests++;
}

int main() {
    srand(time(NULL));
    current_time = rand() % 1000;
    initialize_elevators();

    while (1) {
        for (int i = 0; i < NUM_ELEVATORS; i++) {
            if (elevators[i].destination_floor!= 0) {
                elevators[i].current_floor += elevators[i].direction;
                if (elevators[i].current_floor == elevators[i].destination_floor) {
                    elevators[i].destination_floor = 0;
                }
            } else {
                if (num_floor_requests > 0) {
                    int floor = floor_requests[--num_floor_requests];
                    elevators[i].destination_floor = floor;
                    elevators[i].direction = (floor > elevators[i].current_floor)? 1 : -1;
                } else {
                    elevators[i].destination_floor = (rand() % NUM_FLOORS) + 1;
                    elevators[i].direction = (elevators[i].destination_floor > elevators[i].current_floor)? 1 : -1;
                }
            }
        }

        printf("Current time: %d\n", current_time);
        for (int i = 0; i < NUM_ELEVATORS; i++) {
            printf("Elevator %d: %d -> %d (%d)\n", i+1, elevators[i].current_floor, elevators[i].destination_floor, elevators[i].direction);
        }
        current_time++;
    }

    return 0;
}