//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>

#define MAX_FLOORS 10
#define MAX_ELEVATORS 4
#define MAX_REQUESTS 20

int floors[MAX_FLOORS];
int num_floors;
int elevators[MAX_ELEVATORS];
int num_elevators;
int requests[MAX_REQUESTS];
int num_requests;

void init() {
    num_floors = 0;
    num_elevators = 0;
    num_requests = 0;
}

void add_floor(int floor) {
    floors[num_floors++] = floor;
}

void add_elevator(int elevator) {
    elevators[num_elevators++] = elevator;
}

void add_request(int from_floor, int to_floor) {
    requests[num_requests++] = from_floor;
    requests[num_requests++] = to_floor;
}

int main() {
    init();
    add_floor(0);
    add_floor(1);
    add_floor(2);
    add_elevator(0);
    add_elevator(1);
    add_elevator(2);
    add_request(0, 2);
    add_request(1, 0);

    int curr_floor = 0;
    int curr_elevator = 0;

    while (1) {
        curr_elevator = (curr_elevator + 1) % num_elevators;
        curr_floor = elevators[curr_elevator];

        for (int i = 0; i < num_requests; i += 2) {
            int from_floor = requests[i];
            int to_floor = requests[i+1];

            if (from_floor == curr_floor) {
                curr_floor = to_floor;
                break;
            }
        }

        printf("Elevator %d is at floor %d\n", curr_elevator, curr_floor);
        sleep(1);
    }

    return 0;
}