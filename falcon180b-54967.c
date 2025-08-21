//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define MAX_REQUESTS 100
#define MAX_PASSENGERS 10

struct request {
    int from_floor;
    int to_floor;
    int num_passengers;
};

struct elevator {
    int current_floor;
    int capacity;
    int num_passengers;
};

int main() {
    srand(time(NULL));

    struct request requests[MAX_REQUESTS];
    struct elevator elevators[NUM_ELEVATORS];

    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = rand() % NUM_FLOORS;
        elevators[i].capacity = rand() % MAX_PASSENGERS + 1;
        elevators[i].num_passengers = 0;
    }

    int num_requests = 0;
    while (num_requests < MAX_REQUESTS) {
        struct request new_request;
        new_request.from_floor = rand() % NUM_FLOORS;
        new_request.to_floor = rand() % NUM_FLOORS;
        new_request.num_passengers = rand() % MAX_PASSENGERS + 1;

        int elevator_found = 0;
        for (int i = 0; i < NUM_ELEVATORS; i++) {
            if (elevators[i].current_floor == new_request.from_floor && elevators[i].num_passengers < elevators[i].capacity) {
                elevators[i].num_passengers += new_request.num_passengers;
                elevators[i].current_floor = new_request.to_floor;
                elevator_found = 1;
                break;
            }
        }

        if (elevator_found) {
            requests[num_requests++] = new_request;
        }
    }

    for (int i = 0; i < num_requests; i++) {
        printf("Request %d: From floor %d to floor %d with %d passengers\n", i, requests[i].from_floor, requests[i].to_floor, requests[i].num_passengers);
    }

    return 0;
}