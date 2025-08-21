//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 20
#define MAX_ELEVATORS 5
#define MAX_REQUESTS 50

typedef struct {
    int floor;
    int destination;
    int elevator;
} Request;

typedef struct {
    int floor;
    int direction;
} Elevator;

int main() {
    srand(time(NULL));
    int num_floors = rand() % MAX_FLOORS + 1;
    int num_elevators = rand() % MAX_ELEVATORS + 1;
    int num_requests = rand() % MAX_REQUESTS + 1;

    printf("Welcome to the Elevator Simulation!\n");
    printf("Number of floors: %d\n", num_floors);
    printf("Number of elevators: %d\n", num_elevators);
    printf("Number of requests: %d\n", num_requests);

    int floors[num_floors];
    for (int i = 0; i < num_floors; i++) {
        floors[i] = rand() % num_floors + 1;
    }

    Elevator elevators[num_elevators];
    for (int i = 0; i < num_elevators; i++) {
        elevators[i].floor = rand() % num_floors + 1;
        elevators[i].direction = rand() % 2;
    }

    Request requests[num_requests];
    for (int i = 0; i < num_requests; i++) {
        requests[i].floor = rand() % num_floors + 1;
        requests[i].destination = rand() % num_floors + 1;
        requests[i].elevator = rand() % num_elevators + 1;
    }

    for (int i = 0; i < num_requests; i++) {
        printf("Request %d: Floor %d to Floor %d, Elevator %d\n", i+1, requests[i].floor, requests[i].destination, requests[i].elevator);
    }

    return 0;
}