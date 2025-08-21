//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_PASSENGERS 5

typedef struct Passenger {
    char name[20];
    int floor;
    int destination;
} Passenger;

void simulate_elevator(Passenger passengers[], int num_passengers) {
    int current_floor = 1;
    int target_floor;
    time_t t;

    for (t = 0; t < num_passengers; t++) {
        target_floor = passengers[t].destination;

        // Move the elevator to the target floor
        while (current_floor != target_floor) {
            current_floor++;

            // Simulate waiting for the elevator to reach the target floor
            sleep(rand() % 5);
        }

        // Passengers leave the elevator
        passengers[t].floor = current_floor;
    }

    // The elevator returns to the first floor
    current_floor = 1;
}

int main() {
    Passenger passengers[NUM_PASSENGERS];

    // Create passengers with random destinations
    for (int i = 0; i < NUM_PASSENGERS; i++) {
        passengers[i].floor = rand() % NUM_FLOORS;
        passengers[i].destination = rand() % NUM_FLOORS;
    }

    // Simulate the elevator
    simulate_elevator(passengers, NUM_PASSENGERS);

    return 0;
}