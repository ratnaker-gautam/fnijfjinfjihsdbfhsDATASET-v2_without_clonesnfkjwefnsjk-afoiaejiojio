//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 2

typedef struct {
    int current_floor;
    int destination_floor;
    int elevator_id;
} request;

void initialize_requests(request *requests, int num_requests) {
    for (int i = 0; i < num_requests; i++) {
        requests[i].current_floor = rand() % NUM_FLOORS;
        requests[i].destination_floor = rand() % NUM_FLOORS;
        requests[i].elevator_id = rand() % NUM_ELEVATORS;
    }
}

int compare_requests(const void *a, const void *b) {
    request *request_a = (request *) a;
    request *request_b = (request *) b;

    if (request_a->destination_floor < request_b->destination_floor) {
        return -1;
    } else if (request_a->destination_floor > request_b->destination_floor) {
        return 1;
    } else {
        return 0;
    }
}

void elevator_move(int elevator_id, int current_floor, int destination_floor) {
    printf("Elevator %d is moving from floor %d to floor %d.\n", elevator_id, current_floor, destination_floor);
    sleep(1);
    printf("Elevator %d has arrived at floor %d.\n", elevator_id, destination_floor);
}

int main() {
    srand(time(NULL));

    request requests[NUM_ELEVATORS * 10];
    initialize_requests(requests, NUM_ELEVATORS * 10);

    qsort(requests, NUM_ELEVATORS * 10, sizeof(request), compare_requests);

    for (int i = 0; i < NUM_ELEVATORS * 10; i++) {
        elevator_move(requests[i].elevator_id, requests[i].current_floor, requests[i].destination_floor);
    }

    return 0;
}