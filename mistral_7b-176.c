//MISTRAL-7B DATASET v1.0 Category: Elevator Simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define NUM_FLOORS 10

typedef struct {
    int current_floor;
    bool is_moving;
    bool button_pressed[NUM_FLOORS];
} Elevator;

void simulate_elevator(Elevator *elevator) {
    if (elevator->is_moving) {
        // Simulate elevator moving
        if (elevator->current_floor < elevator->button_pressed[elevator->current_floor] &&
            elevator->button_pressed[elevator->current_floor]) {
            printf("Elevator is moving up to floor %d\n", elevator->button_pressed[elevator->current_floor]);
            elevator->current_floor++;
        } else if (elevator->current_floor > elevator->button_pressed[elevator->current_floor] &&
                   elevator->button_pressed[elevator->current_floor]) {
            printf("Elevator is moving down to floor %d\n", elevator->button_pressed[elevator->current_floor]);
            elevator->current_floor--;
        } else {
            printf("Elevator has reached floor %d\n", elevator->current_floor);
            elevator->is_moving = false;
            for (int i = 0; i < NUM_FLOORS; i++) {
                elevator->button_pressed[i] = false;
            }
        }
    } else {
        // Simulate elevator idle
        if (elevator->button_pressed[elevator->current_floor]) {
            printf("Elevator button pressed on floor %d, elevator starting to move\n", elevator->current_floor);
            elevator->is_moving = true;
        }
    }
}

int main() {
    Elevator elevator = { 0 };

    elevator.button_pressed[1] = true;
    elevator.button_pressed[5] = true;

    for (int i = 0; i < 10; i++) {
        simulate_elevator(&elevator);
    }

    return 0;
}