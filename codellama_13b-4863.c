//Code Llama-13B DATASET v1.0 Category: Elevator Simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_FLOORS 10
#define MAX_CAPACITY 10

typedef struct {
    int current_floor;
    int target_floor;
    bool is_moving;
    int passengers[MAX_CAPACITY];
} Elevator;

void init_elevator(Elevator *elevator) {
    elevator->current_floor = 1;
    elevator->target_floor = 1;
    elevator->is_moving = false;
    for (int i = 0; i < MAX_CAPACITY; i++) {
        elevator->passengers[i] = -1;
    }
}

void update_elevator(Elevator *elevator, int current_time) {
    if (elevator->is_moving) {
        if (current_time >= elevator->target_floor) {
            elevator->is_moving = false;
            elevator->current_floor = elevator->target_floor;
        }
    } else {
        if (elevator->current_floor != elevator->target_floor) {
            elevator->is_moving = true;
            elevator->current_floor = elevator->target_floor;
        }
    }
}

void print_elevator(Elevator *elevator) {
    printf("Elevator: ");
    printf("Current floor: %d, ", elevator->current_floor);
    printf("Target floor: %d, ", elevator->target_floor);
    printf("Is moving: %d\n", elevator->is_moving);
    for (int i = 0; i < MAX_CAPACITY; i++) {
        if (elevator->passengers[i] != -1) {
            printf("Passenger %d on floor %d\n", i, elevator->passengers[i]);
        }
    }
}

int main() {
    Elevator elevator;
    init_elevator(&elevator);

    for (int i = 0; i < MAX_FLOORS; i++) {
        elevator.target_floor = i;
        update_elevator(&elevator, i);
        print_elevator(&elevator);
    }

    return 0;
}