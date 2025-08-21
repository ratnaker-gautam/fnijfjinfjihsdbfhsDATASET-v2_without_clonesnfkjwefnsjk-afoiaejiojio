//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of floors and elevators
#define NUM_FLOORS 10
#define NUM_ELEVATORS 3

// Elevator structure
typedef struct {
    int current_floor;
    int destination_floor;
    int status;
} elevator_t;

// Function prototypes
void initialize_elevators(elevator_t elevators[]);
void simulate_elevators(elevator_t elevators[]);

int main() {
    // Initialize the elevators
    elevator_t elevators[NUM_ELEVATORS];
    initialize_elevators(elevators);

    // Simulate the elevators
    simulate_elevators(elevators);

    return 0;
}

// Initialize the elevators
void initialize_elevators(elevator_t elevators[]) {
    int i;

    for (i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = 0;
        elevators[i].destination_floor = 0;
        elevators[i].status = 0;
    }
}

// Simulate the elevators
void simulate_elevators(elevator_t elevators[]) {
    int i, j, num_requests = 0;
    int floor_requests[NUM_ELEVATORS];

    // Generate random floor requests
    srand(time(NULL));
    for (i = 0; i < NUM_ELEVATORS; i++) {
        floor_requests[i] = rand() % NUM_FLOORS;
        num_requests++;
    }

    // Simulate elevator movement
    while (num_requests > 0) {
        for (i = 0; i < NUM_ELEVATORS; i++) {
            if (elevators[i].status == 0) {
                for (j = 0; j < num_requests; j++) {
                    if (floor_requests[j] == elevators[i].current_floor) {
                        elevators[i].destination_floor = floor_requests[j];
                        elevators[i].status = 1;
                        num_requests--;
                        break;
                    }
                }
            }

            if (elevators[i].status == 1) {
                if (elevators[i].current_floor == elevators[i].destination_floor) {
                    elevators[i].status = 0;
                } else if (elevators[i].current_floor < elevators[i].destination_floor) {
                    elevators[i].current_floor++;
                } else {
                    elevators[i].current_floor--;
                }
            }
        }
    }
}