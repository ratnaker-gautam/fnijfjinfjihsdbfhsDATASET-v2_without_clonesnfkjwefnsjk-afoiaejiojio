//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 20
#define MAX_ELEVATORS 5
#define MAX_REQUESTS 100

typedef struct request {
    int floor;
    int direction;
} Request;

typedef struct elevator {
    int current_floor;
    int destination_floor;
    int direction;
} Elevator;

Elevator elevators[MAX_ELEVATORS];
Request requests[MAX_REQUESTS];

int num_elevators = 0;
int num_requests = 0;

void initialize_elevators() {
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        elevators[i].current_floor = 0;
        elevators[i].destination_floor = 0;
        elevators[i].direction = 0;
    }
}

void add_request(int floor, int direction) {
    if (num_requests >= MAX_REQUESTS) {
        printf("Too many requests!\n");
        return;
    }

    requests[num_requests].floor = floor;
    requests[num_requests].direction = direction;
    num_requests++;
}

void process_request(int elevator_id) {
    Elevator *elevator = &elevators[elevator_id];
    Request *request = &requests[elevator->destination_floor];

    if (elevator->current_floor > request->floor) {
        elevator->direction = -1;
    } else if (elevator->current_floor < request->floor) {
        elevator->direction = 1;
    } else {
        add_request(request->floor, request->direction);
        elevator->destination_floor = 0;
    }
}

void move_elevators() {
    for (int i = 0; i < num_elevators; i++) {
        Elevator *elevator = &elevators[i];

        if (elevator->destination_floor!= 0) {
            if (elevator->current_floor == elevator->destination_floor) {
                process_request(i);
            } else if (elevator->current_floor < elevator->destination_floor) {
                elevator->current_floor++;
            } else {
                elevator->current_floor--;
            }
        } else {
            elevator->current_floor = rand() % MAX_FLOORS;
        }
    }
}

int main() {
    srand(time(NULL));

    initialize_elevators();

    add_request(5, 1);
    add_request(10, -1);
    add_request(15, 1);

    while (num_requests > 0) {
        move_elevators();
    }

    return 0;
}