//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define MAX_REQUESTS 100
#define MAX_PASSENGERS 8
#define MAX_WAIT_TIME 10

struct elevator {
    int current_floor;
    int current_direction;
    int num_passengers;
    int wait_time;
};

struct passenger_request {
    int from_floor;
    int to_floor;
    int wait_time;
};

struct elevator elevators[NUM_ELEVATORS];
struct passenger_request requests[MAX_REQUESTS];

int main() {
    srand(time(NULL));

    // Initialize elevators
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = rand() % NUM_FLOORS;
        elevators[i].current_direction = rand() % 2;
        elevators[i].num_passengers = 0;
        elevators[i].wait_time = 0;
    }

    // Generate requests
    for (int i = 0; i < MAX_REQUESTS; i++) {
        requests[i].from_floor = rand() % NUM_FLOORS;
        requests[i].to_floor = rand() % NUM_FLOORS;
        requests[i].wait_time = rand() % MAX_WAIT_TIME;
    }

    // Simulate elevator movements and passenger requests
    for (int i = 0; i < MAX_REQUESTS; i++) {
        int elevator_id = 0;
        for (int j = 0; j < NUM_ELEVATORS; j++) {
            if (elevators[j].num_passengers < MAX_PASSENGERS) {
                if (elevators[j].current_floor == requests[i].from_floor && elevators[j].current_direction == 1) {
                    elevator_id = j;
                    break;
                } else if (elevators[j].current_floor == requests[i].from_floor && elevators[j].current_direction == 0) {
                    elevator_id = j;
                    break;
                }
            }
        }
        if (elevator_id!= 0) {
            elevators[elevator_id].num_passengers++;
            elevators[elevator_id].wait_time += requests[i].wait_time;
            requests[i].wait_time = 0;
        } else {
            printf("Sorry, no elevator available\n");
        }
    }

    // Print final results
    printf("Elevator 1: %d passengers, wait time %d\n", elevators[0].num_passengers, elevators[0].wait_time);
    printf("Elevator 2: %d passengers, wait time %d\n", elevators[1].num_passengers, elevators[1].wait_time);
    printf("Elevator 3: %d passengers, wait time %d\n", elevators[2].num_passengers, elevators[2].wait_time);

    return 0;
}