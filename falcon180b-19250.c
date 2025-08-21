//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int floor;
    int direction;
} elevator;

elevator create_elevator(int floor) {
    elevator new_elevator;
    new_elevator.floor = floor;
    new_elevator.direction = 1;
    return new_elevator;
}

void move_elevator(elevator *elevator, int floors) {
    if (elevator->direction == 1) {
        elevator->floor += floors;
        if (elevator->floor > 10) {
            elevator->floor = 1;
            elevator->direction = -1;
        }
    } else {
        elevator->floor -= floors;
        if (elevator->floor < 1) {
            elevator->floor = 10;
            elevator->direction = 1;
        }
    }
}

int main() {
    srand(time(NULL));
    int num_floors = rand() % 10 + 1;
    int num_people = rand() % 10 + 1;
    elevator elevator = create_elevator(1);
    int people[num_people];
    for (int i = 0; i < num_people; i++) {
        people[i] = rand() % num_floors + 1;
    }
    int current_floor = 1;
    while (current_floor!= -1) {
        printf("Current floor: %d\n", current_floor);
        for (int i = 0; i < num_people; i++) {
            if (people[i] == current_floor) {
                printf("Person %d enters the elevator.\n", i + 1);
                people[i] = -1;
            }
        }
        if (current_floor == 10) {
            move_elevator(&elevator, -1);
        } else if (current_floor == 1) {
            move_elevator(&elevator, 1);
        } else {
            int direction = rand() % 2;
            if (direction == 0) {
                move_elevator(&elevator, 1);
            } else {
                move_elevator(&elevator, -1);
            }
        }
        current_floor = elevator.floor;
    }
    return 0;
}