//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define NUM_FLOORS 10
#define NUM_ELEVATORS 3

struct elevator {
    int current_floor;
    int destination_floor;
    int status;
};

void elevator_move(struct elevator *elevator, int direction) {
    if (direction == 1) {
        elevator->current_floor++;
    } else {
        elevator->current_floor--;
    }
    printf("Elevator %d moved to floor %d\n", elevator->current_floor, elevator->destination_floor);
}

void elevator_request(struct elevator *elevator, int floor) {
    elevator->destination_floor = floor;
    printf("Elevator %d requested to go to floor %d\n", elevator->destination_floor, elevator->current_floor);
}

void elevator_wait(struct elevator *elevator) {
    printf("Elevator %d waiting\n", elevator->current_floor);
}

int main() {
    srand(time(NULL));
    struct elevator elevators[NUM_ELEVATORS];
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = rand() % NUM_FLOORS;
        elevators[i].destination_floor = rand() % NUM_FLOORS;
        elevators[i].status = 0;
    }
    int num_requests = rand() % 10 + 1;
    for (int i = 0; i < num_requests; i++) {
        int elevator_number = rand() % NUM_ELEVATORS;
        int floor = rand() % NUM_FLOORS;
        elevator_request(&elevators[elevator_number], floor);
    }
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevator_move(&elevators[i], 1);
        elevator_wait(&elevators[i]);
        elevator_move(&elevators[i], -1);
        elevator_wait(&elevators[i]);
    }
    return 0;
}