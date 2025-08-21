//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define CAPACITY 8
#define SIMULATION_TIME 60 // in seconds

enum {
    IDLE,
    MOVING_UP,
    MOVING_DOWN,
    STOPPED
};

struct elevator {
    int current_floor;
    int target_floor;
    int direction;
    int speed;
    int status;
};

void init_elevator(struct elevator *elevator) {
    elevator->current_floor = 0;
    elevator->target_floor = 0;
    elevator->direction = IDLE;
    elevator->speed = 0;
    elevator->status = IDLE;
}

void move_elevator(struct elevator *elevator) {
    switch (elevator->direction) {
        case IDLE:
            break;
        case MOVING_UP:
            elevator->current_floor++;
            if (elevator->current_floor == elevator->target_floor) {
                elevator->direction = IDLE;
            }
            break;
        case MOVING_DOWN:
            elevator->current_floor--;
            if (elevator->current_floor == elevator->target_floor) {
                elevator->direction = IDLE;
            }
            break;
    }
}

void request_elevator(struct elevator *elevator, int target_floor, int direction) {
    if (elevator->status == IDLE) {
        elevator->target_floor = target_floor;
        elevator->direction = direction;
        elevator->status = MOVING_UP;
    } else {
        printf("Elevator is busy. Please wait.\n");
    }
}

int main() {
    srand(time(NULL));

    struct elevator elevator;
    init_elevator(&elevator);

    int num_requests = rand() % 20 + 1; // generate random number of requests

    printf("Simulating elevator for %d floors with %d requests...\n", NUM_FLOORS, num_requests);

    for (int i = 0; i < num_requests; i++) {
        int target_floor = rand() % NUM_FLOORS;
        int direction = rand() % 2? MOVING_UP : MOVING_DOWN;

        request_elevator(&elevator, target_floor, direction);
        move_elevator(&elevator);

        printf("Elevator is on floor %d moving %s.\n", elevator.current_floor, direction == MOVING_UP? "up" : "down");
        sleep(1);
    }

    printf("Simulation complete.\n");

    return 0;
}