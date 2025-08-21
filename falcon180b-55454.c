//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 20
#define MAX_PASSENGERS 20
#define MAX_WAIT_TIME 20

struct elevator {
    int current_floor;
    int requested_floors[MAX_PASSENGERS];
    int num_passengers;
};

void initialize_elevator(struct elevator *elevator) {
    elevator->current_floor = 0;
    elevator->num_passengers = 0;
}

void add_passenger(struct elevator *elevator, int floor) {
    if (elevator->num_passengers < MAX_PASSENGERS) {
        elevator->requested_floors[elevator->num_passengers] = floor;
        elevator->num_passengers++;
    } else {
        printf("Elevator is full.\n");
    }
}

void remove_passenger(struct elevator *elevator) {
    elevator->num_passengers--;
}

void move_elevator(struct elevator *elevator) {
    int i;
    for (i = 0; i < elevator->num_passengers; i++) {
        if (elevator->requested_floors[i] == elevator->current_floor) {
            remove_passenger(elevator);
        } else if (elevator->requested_floors[i] < elevator->current_floor) {
            elevator->current_floor--;
        } else {
            elevator->current_floor++;
        }
    }
}

void wait_for_elevator(int wait_time) {
    printf("Waiting for elevator...\n");
    sleep(wait_time);
}

int main() {
    srand(time(NULL));
    struct elevator elevator;
    initialize_elevator(&elevator);
    int num_passengers = rand() % MAX_PASSENGERS;
    int i;
    for (i = 0; i < num_passengers; i++) {
        int floor = rand() % MAX_FLOORS;
        add_passenger(&elevator, floor);
    }
    int wait_time = rand() % MAX_WAIT_TIME;
    wait_for_elevator(wait_time);
    while (elevator.num_passengers > 0) {
        move_elevator(&elevator);
        wait_time = rand() % MAX_WAIT_TIME;
        wait_for_elevator(wait_time);
    }
    return 0;
}