//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3

typedef struct {
    int current_floor;
    int destination_floor;
    int direction;
} elevator_t;

elevator_t elevators[NUM_ELEVATORS];
int elevator_requests[NUM_ELEVATORS];

void initialize_elevators() {
    int i;
    for (i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = 1;
        elevators[i].destination_floor = 0;
        elevators[i].direction = 1;
        elevator_requests[i] = 0;
    }
}

void simulate_elevators() {
    int i;
    for (i = 0; i < NUM_ELEVATORS; i++) {
        if (elevator_requests[i]) {
            elevators[i].destination_floor = elevator_requests[i];
            elevators[i].direction = (elevators[i].current_floor < elevators[i].destination_floor)? 1 : -1;
        }
        elevators[i].current_floor += elevators[i].direction;
        if (elevators[i].current_floor == elevators[i].destination_floor) {
            elevators[i].current_floor = elevators[i].destination_floor;
            elevators[i].direction = 0;
            elevator_requests[i] = 0;
        }
    }
}

void request_elevator(int elevator_number, int floor) {
    elevator_requests[elevator_number] = floor;
}

int main() {
    int i;
    srand(time(NULL));
    initialize_elevators();

    while (1) {
        printf("Current state of elevators:\n");
        for (i = 0; i < NUM_ELEVATORS; i++) {
            printf("Elevator %d: Current floor %d, destination floor %d, direction %d\n", i + 1, elevators[i].current_floor, elevators[i].destination_floor, elevators[i].direction);
        }
        printf("\n");

        int random_floor;
        int random_elevator;
        do {
            random_floor = rand() % NUM_FLOORS + 1;
            random_elevator = rand() % NUM_ELEVATORS;
        } while (elevators[random_elevator].destination_floor == random_floor);

        request_elevator(random_elevator, random_floor);

        simulate_elevators();

        sleep(1);
    }

    return 0;
}