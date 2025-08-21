//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3

typedef struct {
    int current_floor;
    int destination_floor;
    int direction; // 1 for up, -1 for down
} elevator_t;

elevator_t elevators[NUM_ELEVATORS];
int floor_requests[NUM_ELEVATORS];

void initialize_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = 1;
        elevators[i].destination_floor = 0;
        elevators[i].direction = 1;
    }
}

void request_elevator(int elevator_num, int destination_floor) {
    floor_requests[elevator_num] = destination_floor;
}

void move_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        if (floor_requests[i]!= 0) {
            if (elevators[i].destination_floor!= floor_requests[i]) {
                elevators[i].destination_floor = floor_requests[i];
                elevators[i].direction = (elevators[i].destination_floor > elevators[i].current_floor)? 1 : -1;
            }

            elevators[i].current_floor += elevators[i].direction;

            if (elevators[i].current_floor == elevators[i].destination_floor) {
                elevators[i].destination_floor = 0;
            }
        } else {
            int random_floor = rand() % NUM_FLOORS + 1;
            request_elevator(i, random_floor);
        }
    }
}

void print_elevator_status() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        printf("Elevator %d: Current floor %d, Destination floor %d, Direction %d\n", i+1, elevators[i].current_floor, elevators[i].destination_floor, elevators[i].direction);
    }
}

int main() {
    srand(time(NULL));
    initialize_elevators();

    while (1) {
        move_elevators();
        print_elevator_status();
        sleep(1);
    }

    return 0;
}