//MISTRAL-7B DATASET v1.0 Category: Elevator Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>

#define NUM_FLOORS 4
#define NUM_BUTTONS NUM_FLOORS + 1

typedef struct {
    int current_floor;
    int direction;
} elevator_t;

void print_elevator_state(elevator_t *elevator) {
    printf("Elevator is currently on floor %d.\n", elevator->current_floor);
}

void button_pressed(elevator_t *elevator, int button_number) {
    if (button_number == elevator->current_floor) {
        printf("You are already on floor %d.\n", button_number);
        return;
    }

    if (button_number < elevator->current_floor) {
        elevator->direction = 1;
    } else {
        elevator->direction = -1;
    }

    printf("Elevator received call for floor %d.\n", button_number);
}

void move_elevator(elevator_t *elevator) {
    if (elevator->direction == 1) {
        if (elevator->current_floor < NUM_FLOORS) {
            elevator->current_floor++;
            printf("Elevator moved up to floor %d.\n", elevator->current_floor);
        } else {
            elevator->direction = 0;
        }
    } else if (elevator->direction == -1) {
        if (elevator->current_floor > 0) {
            elevator->current_floor--;
            printf("Elevator moved down to floor %d.\n", elevator->current_floor);
        } else {
            elevator->direction = 0;
        }
    }
}

int main() {
    elevator_t elevator = {0};

    printf("Welcome to the elevator simulation!\n");

    while (1) {
        print_elevator_state(&elevator);

        for (int i = 0; i < NUM_BUTTONS; i++) {
            if (i != elevator.current_floor) {
                button_pressed(&elevator, i);
                break;
            }
        }

        move_elevator(&elevator);
    }

    return 0;
}