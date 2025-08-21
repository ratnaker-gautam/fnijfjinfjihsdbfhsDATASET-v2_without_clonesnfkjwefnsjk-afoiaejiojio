//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 10
#define MAX_ELEVATORS 3
#define MAX_REQUESTS 100

typedef struct {
    int floor;
    int destination;
    int elevator;
} request;

typedef struct {
    int current_floor;
    int destination_floor;
    int current_direction;
    int elevator_number;
} elevator;

elevator elevators[MAX_ELEVATORS];
request requests[MAX_REQUESTS];
int num_elevators = 3;
int num_requests = 0;
int num_floors = 10;

void initialize_elevators() {
    for (int i = 0; i < num_elevators; i++) {
        elevators[i].current_floor = 1;
        elevators[i].destination_floor = 1;
        elevators[i].current_direction = 1;
        elevators[i].elevator_number = i + 1;
    }
}

void add_request(int floor, int destination, int elevator) {
    requests[num_requests].floor = floor;
    requests[num_requests].destination = destination;
    requests[num_requests].elevator = elevator;
    num_requests++;
}

int main() {
    srand(time(NULL));
    initialize_elevators();
    for (int i = 0; i < num_floors; i++) {
        add_request(i, i + 1, rand() % num_elevators + 1);
    }

    for (int i = 0; i < num_requests; i++) {
        printf("Request %d: Floor %d to %d, Elevator %d\n", i + 1, requests[i].floor, requests[i].destination, requests[i].elevator);
    }

    return 0;
}