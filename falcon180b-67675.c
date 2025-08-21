//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define MAX_PASSENGERS 10
#define MAX_WAIT_TIME 30

typedef struct {
    int floor;
    int destination;
    int wait_time;
} Passenger;

void simulate_elevator(Passenger passengers[MAX_PASSENGERS]) {
    int elevator_floor = 0;
    int elevator_direction = 1;
    int elevator_wait_time = 0;

    srand(time(NULL));

    while (elevator_wait_time < MAX_WAIT_TIME) {
        for (int i = 0; i < MAX_PASSENGERS; i++) {
            if (passengers[i].destination == elevator_floor) {
                elevator_wait_time += passengers[i].wait_time;
                break;
            }
        }

        printf("Elevator at floor %d\n", elevator_floor);
        fflush(stdout);

        if (elevator_wait_time >= MAX_WAIT_TIME) {
            elevator_direction = -elevator_direction;
            elevator_wait_time = 0;
        }

        elevator_floor += elevator_direction;

        if (elevator_floor >= NUM_FLOORS) {
            elevator_floor = NUM_FLOORS - 1;
        } else if (elevator_floor < 0) {
            elevator_floor = 0;
        }
    }
}

int main() {
    Passenger passengers[MAX_PASSENGERS];

    for (int i = 0; i < MAX_PASSENGERS; i++) {
        passengers[i].floor = rand() % NUM_FLOORS;
        passengers[i].destination = rand() % NUM_FLOORS;
        passengers[i].wait_time = rand() % MAX_WAIT_TIME;
    }

    simulate_elevator(passengers);

    return 0;
}