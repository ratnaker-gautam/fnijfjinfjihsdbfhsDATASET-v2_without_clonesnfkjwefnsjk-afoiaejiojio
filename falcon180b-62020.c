//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define MAX_REQUESTS 50

typedef struct {
    int floor;
    int direction;
} Request;

typedef struct {
    int id;
    int current_floor;
    int target_floor;
    int current_direction;
} Elevator;

void elevator_move(Elevator* elevator, int target_floor) {
    int distance = abs(elevator->current_floor - target_floor);
    int time_to_move = distance * 2;

    printf("Elevator %d moving from floor %d to floor %d (%.2f seconds)\n", elevator->id, elevator->current_floor, target_floor, time_to_move / 100.0);

    for (int i = 0; i < time_to_move; i++) {
        if (elevator->current_floor < target_floor) {
            elevator->current_floor++;
        } else {
            elevator->current_floor--;
        }
        printf("Elevator %d is on floor %d\n", elevator->id, elevator->current_floor);
        fflush(stdout);
        sleep(1);
    }

    elevator->current_floor = target_floor;
    printf("Elevator %d has reached floor %d\n", elevator->id, elevator->current_floor);
}

void elevator_process_request(Elevator* elevator, Request* request) {
    if (request->floor < elevator->current_floor) {
        elevator_move(elevator, request->floor);
    } else if (request->floor > elevator->current_floor) {
        elevator_move(elevator, request->floor);
    }
}

void elevator_simulation(Elevator elevators[], Request requests[], int num_requests) {
    srand(time(NULL));

    for (int i = 0; i < num_requests; i++) {
        int elevator_id = rand() % NUM_ELEVATORS;
        elevator_process_request(&elevators[elevator_id], &requests[i]);
    }
}

int main() {
    Elevator elevators[NUM_ELEVATORS];
    Request requests[MAX_REQUESTS];

    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].id = i + 1;
        elevators[i].current_floor = rand() % NUM_FLOORS + 1;
        elevators[i].target_floor = 0;
        elevators[i].current_direction = 0;
    }

    for (int i = 0; i < MAX_REQUESTS; i++) {
        requests[i].floor = rand() % NUM_FLOORS + 1;
        requests[i].direction = 0;
    }

    elevator_simulation(elevators, requests, MAX_REQUESTS);

    return 0;
}