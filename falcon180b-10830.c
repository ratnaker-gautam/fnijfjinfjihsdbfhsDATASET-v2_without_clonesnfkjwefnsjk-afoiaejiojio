//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define INITIAL_WAIT_TIME 3
#define ELEVATOR_SPEED 1
#define MAX_REQUESTS 100

typedef struct {
    int floor;
    int direction;
} request_t;

void add_request(request_t requests[], int num_requests, int floor, int direction) {
    if (num_requests >= MAX_REQUESTS) {
        printf("Too many requests, cannot add more.\n");
        return;
    }

    requests[num_requests].floor = floor;
    requests[num_requests].direction = direction;
    num_requests++;
}

int main() {
    srand(time(NULL));

    int elevators[NUM_ELEVATORS];
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i] = rand() % NUM_FLOORS;
    }

    request_t requests[MAX_REQUESTS];
    int num_requests = 0;

    int current_time = INITIAL_WAIT_TIME;

    while (1) {
        printf("Current time: %d\n", current_time);
        for (int i = 0; i < NUM_ELEVATORS; i++) {
            printf("Elevator %d is at floor %d\n", i+1, elevators[i]);
        }

        if (num_requests == 0) {
            printf("No more requests, simulation ended.\n");
            break;
        }

        int closest_elevator;
        for (int i = 0; i < NUM_ELEVATORS; i++) {
            if (elevators[i] == requests[0].floor && (closest_elevator == -1 || abs(elevators[i] - requests[0].floor) < abs(elevators[closest_elevator] - requests[0].floor))) {
                closest_elevator = i;
            }
        }

        elevators[closest_elevator] = requests[0].floor;
        if (requests[0].direction == 1) {
            elevators[closest_elevator]++;
        } else {
            elevators[closest_elevator]--;
        }

        num_requests--;
        current_time += ELEVATOR_SPEED;
    }

    return 0;
}