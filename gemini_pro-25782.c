//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 2

typedef struct {
    int current_floor;
    int destination_floor;
    int direction; // 1 for up, -1 for down
} Elevator;

int main() {
    // Initialize the elevators
    Elevator elevators[NUM_ELEVATORS];
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = 0;
        elevators[i].destination_floor = 0;
        elevators[i].direction = 1;
    }

    // Initialize the floor requests
    int floor_requests[NUM_FLOORS];
    for (int i = 0; i < NUM_FLOORS; i++) {
        floor_requests[i] = 0;
    }

    // Seed the random number generator
    srand(time(NULL));

    // Main simulation loop
    while (1) {
        // Handle floor requests
        for (int i = 0; i < NUM_FLOORS; i++) {
            if (floor_requests[i] > 0) {
                // Find the closest elevator to the floor
                int closest_elevator_index = -1;
                int closest_elevator_distance = NUM_FLOORS;
                for (int j = 0; j < NUM_ELEVATORS; j++) {
                    int distance = abs(elevators[j].current_floor - i);
                    if (distance < closest_elevator_distance) {
                        closest_elevator_index = j;
                        closest_elevator_distance = distance;
                    }
                }

                // Assign the elevator to the floor request
                elevators[closest_elevator_index].destination_floor = i;
                floor_requests[i] = 0;
            }
        }

        // Move the elevators
        for (int i = 0; i < NUM_ELEVATORS; i++) {
            if (elevators[i].current_floor == elevators[i].destination_floor) {
                // Elevator has reached its destination
                elevators[i].direction = 0;
            } else if (elevators[i].current_floor < elevators[i].destination_floor) {
                // Elevator is moving up
                elevators[i].current_floor++;
            } else {
                // Elevator is moving down
                elevators[i].current_floor--;
            }
        }

        // Print the elevator status
        for (int i = 0; i < NUM_ELEVATORS; i++) {
            printf("Elevator %d: current floor %d, destination floor %d, direction %d\n", i, elevators[i].current_floor, elevators[i].destination_floor, elevators[i].direction);
        }

        // Sleep for a bit
        sleep(1);
    }

    return 0;
}