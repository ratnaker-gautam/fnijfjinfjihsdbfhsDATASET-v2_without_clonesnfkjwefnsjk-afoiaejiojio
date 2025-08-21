//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: curious
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 4
#define MAX_REQUESTS 100
#define MAX_WAIT_TIME 10

typedef struct {
    int floor;
    int direction;
} Elevator;

typedef struct {
    int src_floor;
    int dest_floor;
} Request;

Elevator elevators[NUM_ELEVATORS];
Request requests[MAX_REQUESTS];
int num_requests = 0;

void init_elevators() {
    int i;
    for (i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].floor = rand() % NUM_FLOORS;
        elevators[i].direction = (rand() % 2)? 1 : -1;
    }
}

void add_request(int src_floor, int dest_floor) {
    if (num_requests >= MAX_REQUESTS) {
        printf("Sorry, too many requests!\n");
        return;
    }
    requests[num_requests].src_floor = src_floor;
    requests[num_requests].dest_floor = dest_floor;
    num_requests++;
}

void process_request(int elevator_index) {
    Elevator *elevator = &elevators[elevator_index];
    Request *request = &requests[0];

    while (request < &requests[num_requests]) {
        if (request->src_floor == elevator->floor &&
            request->dest_floor == elevator->floor + elevator->direction) {
            elevator->floor += elevator->direction;
            request->src_floor = elevator->floor;
            request->dest_floor = elevator->floor + elevator->direction;
        } else if (request->src_floor == elevator->floor + elevator->direction &&
                   request->dest_floor == elevator->floor) {
            elevator->floor -= elevator->direction;
            request->src_floor = elevator->floor;
            request->dest_floor = elevator->floor + elevator->direction;
        }
        request++;
    }
}

void simulate() {
    int i, j;
    srand(time(NULL));
    init_elevators();

    while (1) {
        for (i = 0; i < NUM_ELEVATORS; i++) {
            process_request(i);
        }

        for (i = 0; i < NUM_ELEVATORS; i++) {
            printf("Elevator %d is at floor %d\n", i + 1, elevators[i].floor);
        }

        for (j = 0; j < MAX_WAIT_TIME; j++) {
            if (num_requests == 0) {
                break;
            }
            sleep(1);
        }
    }
}

int main() {
    int i;
    for (i = 0; i < 10; i++) {
        add_request(i, rand() % NUM_FLOORS);
    }
    simulate();
    return 0;
}