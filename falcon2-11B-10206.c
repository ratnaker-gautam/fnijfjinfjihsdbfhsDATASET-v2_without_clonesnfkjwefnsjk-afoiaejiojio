//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Elevator {
    int floor;
    int passengers;
    int waiting;
};

void elevator_up(struct Elevator *elevator) {
    if (elevator->floor < 10) {
        elevator->floor++;
    } else {
        printf("Elevator reached its maximum floor. Please exit.\n");
        exit(0);
    }
    elevator->waiting--;
}

void elevator_down(struct Elevator *elevator) {
    elevator->floor--;
    elevator->waiting++;
}

void elevator_passengers(struct Elevator *elevator) {
    elevator->passengers += elevator->waiting;
    elevator->waiting = 0;
}

int main() {
    struct Elevator elevator;
    elevator.floor = 1;
    elevator.passengers = 0;
    elevator.waiting = 3;

    printf("The elevator is on floor %d with %d passengers waiting.\n", elevator.floor, elevator.waiting);

    while (elevator.floor!= 10) {
        if (elevator.waiting!= 0) {
            elevator_up(&elevator);
        } else if (elevator.passengers > 0) {
            elevator_down(&elevator);
        } else {
            elevator_passengers(&elevator);
        }
        printf("The elevator is on floor %d with %d passengers waiting.\n", elevator.floor, elevator.waiting);
    }

    return 0;
}