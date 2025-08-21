//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 2
#define MAX_REQUESTS 50
#define MAX_PASSENGERS 10

typedef struct {
    int floor;
    int destination;
    int num_passengers;
} Request;

typedef struct {
    int current_floor;
    int current_direction;
    int num_passengers;
} Elevator;

Request requests[MAX_REQUESTS];
Elevator elevators[NUM_ELEVATORS];

void initialize_requests() {
    for (int i = 0; i < MAX_REQUESTS; i++) {
        requests[i].floor = rand() % NUM_FLOORS;
        requests[i].destination = rand() % NUM_FLOORS;
        requests[i].num_passengers = rand() % MAX_PASSENGERS + 1;
    }
}

void initialize_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = rand() % NUM_FLOORS;
        elevators[i].current_direction = rand() % 2? 1 : -1;
        elevators[i].num_passengers = 0;
    }
}

void process_request(int elevator_index, Request request) {
    elevators[elevator_index].current_floor = request.floor;
    elevators[elevator_index].current_direction = request.destination > elevators[elevator_index].current_floor? 1 : -1;
}

void move_elevator(int elevator_index, int num_floors) {
    elevators[elevator_index].current_floor += num_floors * elevators[elevator_index].current_direction;
}

int main() {
    srand(time(NULL));
    initialize_requests();
    initialize_elevators();

    while (1) {
        for (int i = 0; i < NUM_ELEVATORS; i++) {
            Elevator* elevator = &elevators[i];
            int num_requests = 0;

            for (int j = 0; j < MAX_REQUESTS; j++) {
                Request* request = &requests[j];

                if (request->floor == elevator->current_floor &&
                    (request->destination == elevator->current_floor + elevator->current_direction ||
                     request->destination == elevator->current_floor - elevator->current_direction)) {
                    process_request(i, *request);
                    num_requests++;
                }
            }

            if (num_requests > 0) {
                move_elevator(i, num_requests);
            }
        }
    }

    return 0;
}