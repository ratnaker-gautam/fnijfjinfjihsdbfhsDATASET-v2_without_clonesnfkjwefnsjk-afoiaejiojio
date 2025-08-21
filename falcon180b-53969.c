//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define MAX_REQUESTS 50
#define MAX_PASSENGERS 10

typedef struct {
    int floor;
    int direction;
    int elevator_id;
} Request;

typedef struct {
    int floor;
    int destination;
    int elevator_id;
} Passenger;

int main() {
    srand(time(NULL));

    int floors[NUM_FLOORS];
    for (int i = 0; i < NUM_FLOORS; i++) {
        floors[i] = rand() % NUM_FLOORS;
    }

    int elevators[NUM_ELEVATORS];
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i] = rand() % NUM_FLOORS;
    }

    Request requests[MAX_REQUESTS];
    int num_requests = 0;

    Passenger passengers[MAX_PASSENGERS];
    int num_passengers = 0;

    while (num_requests < MAX_REQUESTS || num_passengers > 0) {
        int choice = rand() % 3;
        if (choice == 0) {
            int floor = rand() % NUM_FLOORS;
            int direction = rand() % 2;
            int elevator_id = rand() % NUM_ELEVATORS;

            if (direction == 0) {
                requests[num_requests].floor = floor;
                requests[num_requests].direction = 1;
                requests[num_requests].elevator_id = elevator_id;
            } else {
                requests[num_requests].floor = floor;
                requests[num_requests].direction = 0;
                requests[num_requests].elevator_id = elevator_id;
            }

            num_requests++;
        } else if (choice == 1 && num_passengers > 0) {
            int passenger_id = rand() % num_passengers;

            passengers[passenger_id].floor = rand() % NUM_FLOORS;
            passengers[passenger_id].destination = rand() % NUM_FLOORS;
            passengers[passenger_id].elevator_id = rand() % NUM_ELEVATORS;

            num_passengers--;
        } else {
            // Do nothing
        }
    }

    for (int i = 0; i < num_requests; i++) {
        printf("Request: Floor %d, Direction %d, Elevator %d\n", requests[i].floor, requests[i].direction, requests[i].elevator_id);
    }

    for (int i = 0; i < num_passengers; i++) {
        printf("Passenger: Floor %d, Destination %d, Elevator %d\n", passengers[i].floor, passengers[i].destination, passengers[i].elevator_id);
    }

    return 0;
}