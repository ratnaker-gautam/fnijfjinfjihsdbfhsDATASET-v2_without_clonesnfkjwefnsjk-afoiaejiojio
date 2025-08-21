//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define MAX_PASSENGERS 10
#define MAX_WAIT_TIME 10

// Data structures
typedef struct {
    int current_floor;
    int destination_floor;
    int num_passengers;
} Elevator;

Elevator elevators[NUM_ELEVATORS];

int main() {
    srand(time(NULL));

    // Initialize elevators
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = rand() % NUM_FLOORS;
        elevators[i].destination_floor = -1;
        elevators[i].num_passengers = 0;
    }

    // Simulate elevator movements
    while (1) {
        for (int i = 0; i < NUM_ELEVATORS; i++) {
            if (elevators[i].destination_floor!= -1) {
                // Elevator is moving to a destination floor
                if (elevators[i].current_floor < elevators[i].destination_floor) {
                    elevators[i].current_floor++;
                } else if (elevators[i].current_floor > elevators[i].destination_floor) {
                    elevators[i].current_floor--;
                }

                if (elevators[i].current_floor == elevators[i].destination_floor) {
                    // Elevator has reached its destination
                    elevators[i].destination_floor = -1;
                    elevators[i].num_passengers = 0;
                }
            } else {
                // Elevator is idle
                int idle_time = rand() % MAX_WAIT_TIME;
                for (int j = 0; j < idle_time; j++) {
                    for (int k = 0; k < NUM_ELEVATORS; k++) {
                        if (k!= i && elevators[k].destination_floor!= -1) {
                            // Passengers are boarding other elevators
                            elevators[k].num_passengers++;
                        }
                    }
                    printf("Elevator %d is idle on floor %d\n", i + 1, elevators[i].current_floor);
                    fflush(stdout);
                    usleep(100000); // Sleep for 0.1 seconds
                }

                // Elevator starts moving to a random floor
                elevators[i].destination_floor = rand() % NUM_FLOORS;
            }
        }

        usleep(100000); // Sleep for 0.1 seconds
    }

    return 0;
}