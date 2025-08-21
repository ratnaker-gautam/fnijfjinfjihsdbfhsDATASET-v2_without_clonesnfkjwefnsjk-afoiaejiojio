//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 20
#define MAX_ELEVATORS 4
#define INITIAL_WAIT_TIME 3

struct elevator {
    int current_floor;
    int destination_floor;
    int waiting_time;
};

void initialize_elevators(struct elevator* elevators, int num_elevators) {
    for (int i = 0; i < num_elevators; i++) {
        elevators[i].current_floor = 0;
        elevators[i].destination_floor = 0;
        elevators[i].waiting_time = 0;
    }
}

void request_elevator(struct elevator* elevators, int num_elevators, int floor) {
    for (int i = 0; i < num_elevators; i++) {
        if (elevators[i].current_floor == floor) {
            elevators[i].destination_floor = floor;
            elevators[i].waiting_time = 0;
            return;
        }
    }
    for (int i = 0; i < num_elevators; i++) {
        if (elevators[i].current_floor == 0) {
            elevators[i].destination_floor = floor;
            elevators[i].waiting_time = INITIAL_WAIT_TIME;
            return;
        }
    }
}

void move_elevator(struct elevator* elevators, int num_elevators, int direction) {
    for (int i = 0; i < num_elevators; i++) {
        if (elevators[i].current_floor!= elevators[i].destination_floor) {
            if (direction == 1) {
                elevators[i].current_floor++;
            } else {
                elevators[i].current_floor--;
            }
            elevators[i].waiting_time++;
        } else {
            elevators[i].current_floor = elevators[i].destination_floor;
        }
    }
}

void print_elevator_status(struct elevator* elevators, int num_elevators) {
    for (int i = 0; i < num_elevators; i++) {
        printf("Elevator %d: Current floor %d, destination floor %d, waiting time %d\n", i+1, elevators[i].current_floor, elevators[i].destination_floor, elevators[i].waiting_time);
    }
}

int main() {
    srand(time(NULL));
    int num_floors = rand() % MAX_FLOORS + 1;
    int num_elevators = rand() % MAX_ELEVATORS + 1;
    struct elevator elevators[MAX_ELEVATORS];
    initialize_elevators(elevators, num_elevators);

    int num_requests = rand() % 10 + 1;
    for (int i = 0; i < num_requests; i++) {
        int floor = rand() % num_floors + 1;
        request_elevator(elevators, num_elevators, floor);
    }

    int num_steps = rand() % 10 + 1;
    for (int i = 0; i < num_steps; i++) {
        move_elevator(elevators, num_elevators, rand() % 2);
    }

    print_elevator_status(elevators, num_elevators);

    return 0;
}