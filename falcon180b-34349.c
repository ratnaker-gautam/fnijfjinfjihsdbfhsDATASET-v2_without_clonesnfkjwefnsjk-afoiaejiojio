//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

#define MAX_FLOORS 10
#define MAX_ELEVATORS 4
#define MAX_REQUESTS 20
#define MAX_PASSENGERS 10
#define MAX_WAIT_TIME 10

typedef struct {
    int floor;
    int destination;
    int elevator;
    int wait_time;
} request;

typedef struct {
    int floor;
    int passengers;
} elevator;

elevator elevators[MAX_ELEVATORS];
request requests[MAX_REQUESTS];

int current_time = 0;

void initialize_elevators() {
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        elevators[i].floor = 1;
        elevators[i].passengers = 0;
    }
}

void generate_requests() {
    for (int i = 0; i < MAX_REQUESTS; i++) {
        requests[i].floor = rand() % MAX_FLOORS + 1;
        requests[i].destination = rand() % MAX_FLOORS + 1;
        requests[i].elevator = -1;
        requests[i].wait_time = 0;
    }
}

void elevator_move(int elevator_num, int direction) {
    int current_floor = elevators[elevator_num].floor;
    int destination_floor = current_floor + direction;

    if (destination_floor > MAX_FLOORS) {
        destination_floor = MAX_FLOORS;
    } else if (destination_floor < 1) {
        destination_floor = 1;
    }

    if (elevators[elevator_num].passengers == 0) {
        elevators[elevator_num].floor = destination_floor;
    } else {
        for (int i = current_floor; i!= destination_floor; i += direction) {
            if (requests[i].destination == destination_floor) {
                requests[i].elevator = elevator_num;
                elevators[elevator_num].passengers++;
                break;
            }
        }

        if (requests[destination_floor].elevator == elevator_num) {
            elevators[elevator_num].passengers--;
            requests[destination_floor].elevator = -1;
        }
    }
}

void handle_requests() {
    for (int i = 0; i < MAX_REQUESTS; i++) {
        if (requests[i].elevator == -1) {
            for (int j = 0; j < MAX_ELEVATORS; j++) {
                if (elevators[j].passengers == 0) {
                    elevator_move(j, 1);
                    requests[i].elevator = j;
                    break;
                }
            }
        }
    }
}

void update_time() {
    current_time++;
}

void main() {
    initialize_elevators();
    generate_requests();

    while (current_time < MAX_WAIT_TIME) {
        handle_requests();
        update_time();
    }

    for (int i = 0; i < MAX_REQUESTS; i++) {
        if (requests[i].elevator!= -1) {
            printf("Request %d: Floor %d to %d, Elevator %d, Wait Time %d\n", i+1, requests[i].floor, requests[i].destination, requests[i].elevator, requests[i].wait_time);
        }
    }
}