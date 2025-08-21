//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define MAX_REQUESTS 100

typedef struct {
    int floor;
    int direction; // 1 for up, -1 for down
} request;

typedef struct {
    int current_floor;
    int target_floor;
    int direction;
} elevator;

void generate_requests(request* requests, int num_requests) {
    srand(time(NULL));

    for (int i = 0; i < num_requests; i++) {
        requests[i].floor = rand() % NUM_FLOORS + 1;
        requests[i].direction = rand() % 2? 1 : -1;
    }
}

void simulate_elevator(elevator* elevator, request* requests, int num_requests) {
    elevator->current_floor = rand() % NUM_FLOORS + 1;
    elevator->target_floor = elevator->current_floor;
    elevator->direction = rand() % 2? 1 : -1;

    int num_served_requests = 0;

    while (num_served_requests < num_requests && elevator->target_floor!= requests[num_served_requests].floor) {
        if (elevator->direction == 1 && elevator->current_floor < elevator->target_floor) {
            elevator->current_floor++;
        } else if (elevator->direction == -1 && elevator->current_floor > elevator->target_floor) {
            elevator->current_floor--;
        }
    }

    for (int i = 0; i < num_requests; i++) {
        if (elevator->current_floor == requests[i].floor && elevator->direction == requests[i].direction) {
            num_served_requests++;
        }
    }
}

int main() {
    request requests[MAX_REQUESTS];
    elevator elevators[NUM_ELEVATORS];

    generate_requests(requests, MAX_REQUESTS);

    for (int i = 0; i < NUM_ELEVATORS; i++) {
        simulate_elevator(&elevators[i], requests, MAX_REQUESTS);
    }

    return 0;
}