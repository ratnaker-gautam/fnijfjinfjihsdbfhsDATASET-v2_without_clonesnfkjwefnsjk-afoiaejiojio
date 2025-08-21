//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define MAX_PASSENGERS 4
#define MAX_REQUESTS 20
#define MAX_WAIT_TIME 10

typedef struct {
    int floor;
    int destination;
    int passenger_count;
} Request;

typedef struct {
    int floor;
    int capacity;
    int passenger_count;
} Elevator;

void initialize_elevators(Elevator* elevators) {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].floor = rand() % NUM_FLOORS;
        elevators[i].capacity = MAX_PASSENGERS;
        elevators[i].passenger_count = 0;
    }
}

void print_elevator_status(Elevator* elevators) {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        printf("Elevator %d: Floor %d, Capacity %d, Passengers %d\n", i+1, elevators[i].floor, elevators[i].capacity, elevators[i].passenger_count);
    }
}

void generate_request(Request* request) {
    request->floor = rand() % NUM_FLOORS;
    request->destination = rand() % NUM_FLOORS;
    request->passenger_count = rand() % MAX_PASSENGERS + 1;
}

void handle_request(Elevator* elevators, Request* request) {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        if (elevators[i].floor == request->floor && elevators[i].passenger_count < elevators[i].capacity) {
            elevators[i].passenger_count++;
            elevators[i].floor = request->destination;
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    Elevator elevators[NUM_ELEVATORS];
    initialize_elevators(elevators);

    Request requests[MAX_REQUESTS];
    for (int i = 0; i < MAX_REQUESTS; i++) {
        generate_request(&requests[i]);
        handle_request(elevators, &requests[i]);
    }

    print_elevator_status(elevators);

    return 0;
}