//Code Llama-13B DATASET v1.0 Category: Elevator Simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 10

typedef struct {
    int current_floor;
    int destination_floor;
    int direction;
    int speed;
} Elevator;

void init_elevator(Elevator* elevator) {
    elevator->current_floor = 1;
    elevator->destination_floor = 1;
    elevator->direction = 0;
    elevator->speed = 1;
}

void move_elevator(Elevator* elevator) {
    int new_floor = elevator->current_floor;
    if (elevator->direction == 1) {
        new_floor++;
    } else if (elevator->direction == -1) {
        new_floor--;
    }
    if (new_floor > MAX_FLOORS || new_floor < 1) {
        return;
    }
    elevator->current_floor = new_floor;
}

void set_destination_floor(Elevator* elevator, int floor) {
    elevator->destination_floor = floor;
    elevator->direction = floor - elevator->current_floor;
}

void simulate_elevator(Elevator* elevator) {
    while (elevator->current_floor != elevator->destination_floor) {
        move_elevator(elevator);
        printf("Elevator is on floor %d\n", elevator->current_floor);
    }
}

int main() {
    Elevator elevator;
    init_elevator(&elevator);
    set_destination_floor(&elevator, 5);
    simulate_elevator(&elevator);
    return 0;
}