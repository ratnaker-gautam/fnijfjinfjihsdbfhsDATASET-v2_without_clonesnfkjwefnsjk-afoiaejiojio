//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define MAX_REQUESTS 100

typedef struct {
    int floor;
    int direction;
} request_t;

void elevator_move(int elevator, int floor, int direction) {
    printf("Elevator %d moving to floor %d in %s direction\n", elevator, floor, (direction == 1)? "up" : "down");
}

void elevator_open(int elevator, int floor) {
    printf("Elevator %d opens at floor %d\n", elevator, floor);
}

void elevator_close(int elevator, int floor) {
    printf("Elevator %d closes at floor %d\n", elevator, floor);
}

void process_request(int elevator, request_t* request) {
    elevator_move(elevator, request->floor, request->direction);
    elevator_open(elevator, request->floor);
    elevator_close(elevator, request->floor);
}

void generate_requests(request_t requests[], int num_requests) {
    srand(time(NULL));
    for (int i = 0; i < num_requests; i++) {
        requests[i].floor = rand() % NUM_FLOORS;
        requests[i].direction = (rand() % 2)? 1 : -1;
    }
}

int main() {
    request_t requests[MAX_REQUESTS];
    generate_requests(requests, MAX_REQUESTS);

    int elevator_positions[NUM_ELEVATORS] = {0};
    int elevator_directions[NUM_ELEVATORS] = {1};

    for (int i = 0; i < MAX_REQUESTS; i++) {
        int elevator = -1;
        for (int j = 0; j < NUM_ELEVATORS; j++) {
            if (elevator_positions[j] == requests[i].floor && elevator_directions[j] == requests[i].direction) {
                elevator = j;
                break;
            }
        }

        if (elevator == -1) {
            for (int j = 0; j < NUM_ELEVATORS; j++) {
                if (elevator_positions[j] == 0) {
                    elevator = j;
                    break;
                }
            }

            elevator_positions[elevator] = requests[i].floor;
            elevator_directions[elevator] = requests[i].direction;
        } else {
            continue;
        }

        process_request(elevator, &requests[i]);
    }

    return 0;
}