//Code Llama-13B DATASET v1.0 Category: Elevator Simulation ; Style: surprised
/*
 * Elevator Simulation
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define FLOORS 10
#define PEOPLE 5

typedef struct {
    int current_floor;
    int destination_floor;
    int direction;
    int state;
} elevator_t;

void init_elevator(elevator_t *elevator) {
    elevator->current_floor = 0;
    elevator->destination_floor = 0;
    elevator->direction = 0;
    elevator->state = 0;
}

void move_elevator(elevator_t *elevator) {
    if (elevator->state == 0) {
        // Elevator is idle, no one is inside
        elevator->current_floor = 0;
        elevator->destination_floor = 0;
        elevator->direction = 0;
        elevator->state = 1;
    } else if (elevator->state == 1) {
        // Elevator is moving up
        elevator->current_floor++;
        if (elevator->current_floor == elevator->destination_floor) {
            elevator->state = 2;
        }
    } else if (elevator->state == 2) {
        // Elevator is moving down
        elevator->current_floor--;
        if (elevator->current_floor == elevator->destination_floor) {
            elevator->state = 3;
        }
    } else if (elevator->state == 3) {
        // Elevator is idle, someone is inside
        elevator->current_floor = 0;
        elevator->destination_floor = 0;
        elevator->direction = 0;
        elevator->state = 1;
    }
}

int main() {
    elevator_t elevator;
    init_elevator(&elevator);

    int i, j;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 5; j++) {
            move_elevator(&elevator);
        }
        printf("Elevator is at floor %d\n", elevator.current_floor);
    }

    return 0;
}