//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define MAX_REQUESTS 100

typedef struct {
    int floor;
    int destination;
} request_t;

void elevator_move(int elevator, int direction) {
    printf("Elevator %d moving %s\n", elevator, direction == 1? "up" : "down");
}

void elevator_open_doors(int elevator) {
    printf("Elevator %d opening doors\n", elevator);
}

void elevator_close_doors(int elevator) {
    printf("Elevator %d closing doors\n", elevator);
}

void elevator_process_request(int elevator, request_t *request) {
    if (request->destination > elevator) {
        elevator_move(elevator, 1);
    } else if (request->destination < elevator) {
        elevator_move(elevator, 0);
    } else {
        printf("Elevator %d arrived at floor %d\n", elevator, request->destination);
        elevator_open_doors(elevator);
        sleep(1);
        elevator_close_doors(elevator);
        elevator_move(elevator, 0);
    }
}

void elevator_dispatch(int elevator, request_t *requests, int num_requests) {
    while (num_requests > 0) {
        int index = rand() % num_requests;
        elevator_process_request(elevator, &requests[index]);
        num_requests--;
    }
}

int main() {
    srand(time(NULL));

    request_t requests[MAX_REQUESTS];
    int num_requests = 0;

    for (int i = 0; i < NUM_FLOORS; i++) {
        for (int j = 0; j < NUM_ELEVATORS; j++) {
            requests[num_requests].floor = i;
            requests[num_requests].destination = rand() % NUM_FLOORS;
            num_requests++;
        }
    }

    for (int i = 0; i < NUM_ELEVATORS; i++) {
        printf("Elevator %d starting at floor %d\n", i, rand() % NUM_FLOORS);
        elevator_dispatch(i, requests, num_requests);
    }

    return 0;
}