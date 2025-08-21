//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define MAX_REQUESTS 50

struct request {
    int floor;
    int elevator;
};

struct elevator {
    int current_floor;
    int direction;
    int requests[MAX_REQUESTS];
    int num_requests;
};

void add_request(struct elevator *elevator, int floor, int elevator_num) {
    if (elevator->num_requests >= MAX_REQUESTS) {
        printf("Elevator %d is full, cannot add request for floor %d\n", elevator_num, floor);
        return;
    }
    elevator->requests[elevator->num_requests++] = floor;
    printf("Request added for elevator %d to visit floor %d\n", elevator_num, floor);
}

void move_elevator(struct elevator *elevator, int direction) {
    if (direction == 1 && elevator->current_floor < NUM_FLOORS - 1) {
        elevator->current_floor++;
    } else if (direction == -1 && elevator->current_floor > 0) {
        elevator->current_floor--;
    }
}

int main() {
    srand(time(NULL));
    struct elevator elevators[NUM_ELEVATORS];
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = rand() % NUM_FLOORS;
        elevators[i].direction = 1;
        elevators[i].num_requests = 0;
    }
    int requests[MAX_REQUESTS];
    for (int i = 0; i < MAX_REQUESTS; i++) {
        requests[i] = rand() % NUM_FLOORS;
    }
    for (int i = 0; i < MAX_REQUESTS; i++) {
        add_request(&elevators[rand() % NUM_ELEVATORS], requests[i], rand() % NUM_ELEVATORS);
    }
    return 0;
}