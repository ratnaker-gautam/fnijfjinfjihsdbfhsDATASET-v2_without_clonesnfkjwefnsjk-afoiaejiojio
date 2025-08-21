//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define MAX_ELEVATORS 4
#define MAX_REQUESTS 100

struct request {
    int floor;
    int direction;
};

struct elevator {
    int floor;
    int direction;
    int capacity;
    int requests[MAX_REQUESTS];
    int num_requests;
};

void add_request(struct elevator *elevator, int floor, int direction) {
    if (elevator->num_requests >= MAX_REQUESTS) {
        printf("Elevator is full!\n");
        return;
    }

    elevator->requests[elevator->num_requests] = floor;
    elevator->num_requests++;
}

int main() {
    srand(time(NULL));

    struct elevator elevators[MAX_ELEVATORS];

    for (int i = 0; i < MAX_ELEVATORS; i++) {
        elevators[i].floor = rand() % NUM_FLOORS;
        elevators[i].direction = rand() % 2;
        elevators[i].capacity = rand() % 5 + 1;
        elevators[i].num_requests = 0;
    }

    int num_elevators = MAX_ELEVATORS;
    int num_floors = NUM_FLOORS;

    while (num_elevators > 0) {
        int elevator_index = rand() % num_elevators;
        struct elevator *elevator = &elevators[elevator_index];

        if (elevator->num_requests == 0) {
            int idle_time = rand() % 10;
            printf("Elevator %d is idle for %d seconds.\n", elevator_index + 1, idle_time);
            sleep(idle_time);
        } else {
            int floor = elevator->requests[0];
            int direction = elevator->direction;

            if (direction == 0 && floor > elevator->floor) {
                elevator->floor++;
            } else if (direction == 1 && floor < elevator->floor) {
                elevator->floor--;
            }

            for (int i = 0; i < elevator->num_requests; i++) {
                if (elevator->requests[i] == floor) {
                    elevator->requests[i] = -1;
                    elevator->num_requests--;
                    printf("Elevator %d stops at floor %d.\n", elevator_index + 1, floor);

                    int passenger_count = rand() % elevator->capacity + 1;
                    printf("There are %d passengers on board.\n", passenger_count);

                    if (direction == 0) {
                        elevator->floor++;
                    } else {
                        elevator->floor--;
                    }

                    break;
                }
            }
        }
    }

    return 0;
}