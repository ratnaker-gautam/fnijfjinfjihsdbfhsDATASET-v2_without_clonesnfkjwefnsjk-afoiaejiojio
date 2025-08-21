//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define ELEVATOR_SPEED 2
#define MAX_PASSENGERS 10

enum {
    UP,
    DOWN,
    IDLE,
    STOPPED
};

struct elevator {
    int current_floor;
    int destination_floor;
    int status;
};

void initialize_elevators(struct elevator *elevators) {
    int i;
    for (i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = 0;
        elevators[i].destination_floor = 0;
        elevators[i].status = IDLE;
    }
}

void request_elevator(struct elevator *elevators, int floor) {
    int i;
    for (i = 0; i < NUM_ELEVATORS; i++) {
        if (elevators[i].status == IDLE) {
            elevators[i].current_floor = floor;
            elevators[i].destination_floor = 0;
            elevators[i].status = UP;
            return;
        }
    }
}

void move_elevator(struct elevator *elevators, int elevator_num, int direction) {
    int current_floor = elevators[elevator_num].current_floor;
    int destination_floor = elevators[elevator_num].destination_floor;
    int i;

    if (direction == UP) {
        for (i = current_floor; i < destination_floor; i++) {
            printf("Elevator %d is at floor %d\n", elevator_num, i);
            fflush(stdout);
            sleep(ELEVATOR_SPEED);
        }
    } else if (direction == DOWN) {
        for (i = current_floor; i > destination_floor; i--) {
            printf("Elevator %d is at floor %d\n", elevator_num, i);
            fflush(stdout);
            sleep(ELEVATOR_SPEED);
        }
    }

    elevators[elevator_num].current_floor = destination_floor;
    elevators[elevator_num].status = IDLE;
}

void main() {
    struct elevator elevators[NUM_ELEVATORS];
    int request_floor;
    int i;

    srand(time(NULL));
    initialize_elevators(elevators);

    while (1) {
        request_floor = rand() % NUM_FLOORS;
        request_elevator(elevators, request_floor);
        move_elevator(elevators, 0, UP);
        move_elevator(elevators, 1, DOWN);
        move_elevator(elevators, 2, DOWN);
    }
}