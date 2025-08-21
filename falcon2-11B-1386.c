//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int floor;
    int direction;
    int speed;
} elevator_state;

void elevator_up(elevator_state* elevator) {
    if (elevator->floor < 10) {
        elevator->floor++;
        printf("Elevator going up to floor %d at speed %d\n", elevator->floor, elevator->speed);
    } else {
        elevator->direction = -1;
    }
}

void elevator_down(elevator_state* elevator) {
    if (elevator->floor > 1) {
        elevator->floor--;
        printf("Elevator going down to floor %d at speed %d\n", elevator->floor, elevator->speed);
    } else {
        elevator->direction = 1;
    }
}

void elevator_stop(elevator_state* elevator) {
    if (elevator->direction == 1) {
        elevator->floor++;
        printf("Elevator stopped at floor %d\n", elevator->floor);
    } else {
        elevator->floor--;
        printf("Elevator stopped at floor %d\n", elevator->floor);
    }
}

int main() {
    elevator_state elevator;
    elevator.floor = 1;
    elevator.direction = 1;
    elevator.speed = 5;

    printf("Initial state: %d %d %d\n", elevator.floor, elevator.direction, elevator.speed);

    while (elevator.direction!= 0) {
        if (elevator.floor < 10) {
            if (elevator.direction == 1) {
                elevator_up(&elevator);
            } else if (elevator.direction == -1) {
                elevator_down(&elevator);
            }
        } else {
            elevator_stop(&elevator);
        }
    }

    return 0;
}