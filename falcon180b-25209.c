//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

#define NUM_FLOORS 5
#define NUM_ELEVATORS 2
#define NUM_REQUESTS 10

typedef struct {
    int floor;
    int destination;
    int elevator;
} request;

request requests[NUM_REQUESTS];
int elevator_pos[NUM_ELEVATORS];
int elevator_dir[NUM_ELEVATORS];

void move_elevator(int elevator, int direction) {
    int new_pos = elevator_pos[elevator] + (direction * 2);
    if (new_pos >= NUM_FLOORS) {
        new_pos = 0;
    } else if (new_pos < 0) {
        new_pos = NUM_FLOORS - 1;
    }
    elevator_pos[elevator] = new_pos;
}

void process_request(int request_num) {
    int elevator = -1;
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        if (elevator_pos[i] == requests[request_num].floor &&
            elevator_dir[i] == requests[request_num].destination) {
            elevator = i;
            break;
        }
    }
    if (elevator == -1) {
        printf("Request %d: No elevator available.\n", request_num);
    } else {
        printf("Request %d: Elevator %d assigned.\n", request_num, elevator);
        move_elevator(elevator, requests[request_num].destination);
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < NUM_REQUESTS; i++) {
        requests[i].floor = rand() % NUM_FLOORS;
        requests[i].destination = rand() % 2 == 0? 1 : -1;
        requests[i].elevator = -1;
    }
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevator_pos[i] = rand() % NUM_FLOORS;
        elevator_dir[i] = rand() % 2 == 0? 1 : -1;
    }
    for (int i = 0; i < NUM_REQUESTS; i++) {
        process_request(i);
    }
    return 0;
}