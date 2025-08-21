//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define MAX_REQUESTS 20
#define MAX_WAIT_TIME 10

struct request {
    int from_floor;
    int to_floor;
    int elevator_id;
};

void elevator_move(int elevator_id, int current_floor, int direction) {
    printf("Elevator %d is moving %s from floor %d.\n", elevator_id, (direction == 1)? "up" : "down", current_floor);
}

void process_request(struct request *request, int *elevator_status, int *elevator_current_floor, int *elevator_direction) {
    int i;
    for (i = 0; i < NUM_ELEVATORS; i++) {
        if (elevator_status[i] == 0) {
            elevator_status[i] = 1;
            *elevator_current_floor = request->from_floor;
            *elevator_direction = (request->to_floor > *elevator_current_floor)? 1 : -1;
            elevator_move(i+1, *elevator_current_floor, *elevator_direction);
            return;
        }
    }
    printf("Sorry, all elevators are busy. Please wait.\n");
}

int main() {
    int i, j, k, num_requests = 0;
    int elevator_status[NUM_ELEVATORS] = {0};
    int elevator_current_floor[NUM_ELEVATORS] = {0};
    int elevator_direction[NUM_ELEVATORS] = {0};
    struct request requests[MAX_REQUESTS];

    srand(time(NULL));

    for (i = 0; i < NUM_FLOORS; i++) {
        for (j = 0; j < NUM_ELEVATORS; j++) {
            elevator_current_floor[j] = i;
            elevator_move(j+1, i, 0);
        }
    }

    while (num_requests < MAX_REQUESTS) {
        int from_floor, to_floor, elevator_id;
        from_floor = rand() % NUM_FLOORS;
        to_floor = rand() % NUM_FLOORS;
        while (from_floor == to_floor) {
            to_floor = rand() % NUM_FLOORS;
        }
        elevator_id = rand() % NUM_ELEVATORS;

        requests[num_requests].from_floor = from_floor;
        requests[num_requests].to_floor = to_floor;
        requests[num_requests].elevator_id = elevator_id;
        num_requests++;
    }

    for (i = 0; i < num_requests; i++) {
        process_request(&requests[i], elevator_status, &elevator_current_floor[requests[i].elevator_id-1], &elevator_direction[requests[i].elevator_id-1]);
        sleep(1);
    }

    return 0;
}