//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_PASSENGERS 20

struct elevator {
    int current_floor;
    int destination_floor;
    int direction;
};

struct passenger {
    int current_floor;
    int destination_floor;
};

void init_elevator(struct elevator *elevator) {
    elevator->current_floor = 0;
    elevator->destination_floor = 0;
    elevator->direction = 1;
}

void init_passenger(struct passenger *passenger) {
    passenger->current_floor = rand() % NUM_FLOORS;
    passenger->destination_floor = rand() % NUM_FLOORS;
}

void move_elevator(struct elevator *elevator, int floor) {
    if (floor > elevator->current_floor && elevator->direction == 1) {
        elevator->current_floor++;
    } else if (floor < elevator->current_floor && elevator->direction == -1) {
        elevator->current_floor--;
    }
}

void request_elevator(struct elevator *elevator, struct passenger *passenger) {
    if (elevator->current_floor == passenger->current_floor && elevator->direction == 1) {
        elevator->destination_floor = passenger->destination_floor;
        elevator->direction = -1;
    } else if (elevator->current_floor == passenger->current_floor && elevator->direction == -1) {
        elevator->destination_floor = passenger->destination_floor;
        elevator->direction = 1;
    }
}

int main() {
    srand(time(NULL));

    struct elevator elevator;
    init_elevator(&elevator);

    struct passenger passengers[NUM_PASSENGERS];
    for (int i = 0; i < NUM_PASSENGERS; i++) {
        init_passenger(&passengers[i]);
    }

    int simulation_time = 0;

    while (simulation_time < 1000) {
        for (int i = 0; i < NUM_PASSENGERS; i++) {
            if (passengers[i].current_floor!= passengers[i].destination_floor) {
                request_elevator(&elevator, &passengers[i]);
            }
        }

        move_elevator(&elevator, elevator.destination_floor);

        for (int i = 0; i < NUM_PASSENGERS; i++) {
            if (passengers[i].current_floor == passengers[i].destination_floor) {
                passengers[i].current_floor = rand() % NUM_FLOORS;
                passengers[i].destination_floor = rand() % NUM_FLOORS;
            }
        }

        simulation_time++;
    }

    return 0;
}