//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct elevator {
    int current_floor;
    int destination_floor;
    int direction;
};

void elevator_move(struct elevator* e) {
    if (e->destination_floor > e->current_floor) {
        e->current_floor++;
        e->direction = 1;
    } else if (e->destination_floor < e->current_floor) {
        e->current_floor--;
        e->direction = -1;
    } else {
        e->destination_floor = 0;
        e->direction = 0;
    }
}

void elevator_request(struct elevator* e, int floor) {
    if (e->destination_floor == 0) {
        e->destination_floor = floor;
        e->direction = (floor > e->current_floor)? 1 : -1;
    }
}

void print_elevator_status(struct elevator* e) {
    printf("Elevator is currently on floor %d and moving %s\n", e->current_floor, (e->direction == 1)? "up" : "down");
}

int main() {
    srand(time(NULL));
    struct elevator elevator;
    elevator.current_floor = rand() % 10;
    elevator.destination_floor = 0;
    elevator.direction = 0;

    int num_requests = rand() % 5 + 1;

    for (int i = 0; i < num_requests; i++) {
        int floor = rand() % 10;
        elevator_request(&elevator, floor);
        printf("Request for floor %d received\n", floor);
        print_elevator_status(&elevator);
        elevator_move(&elevator);
    }

    return 0;
}