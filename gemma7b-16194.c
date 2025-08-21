//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 5
#define NUM_PASSENGERS 10

typedef struct Passenger {
    char name[20];
    int floor;
    int destination;
} Passenger;

void simulate_elevator(Passenger *passengers) {
    int current_floor = 1;
    int destination_floor;
    int i;

    for (i = 0; i < NUM_PASSENGERS; i++) {
        destination_floor = passengers[i].destination;

        if (current_floor != destination_floor) {
            // Move the elevator to the destination floor
            current_floor = destination_floor;

            // Ring the bell for the destination floor
            printf("Ring! Floor %d\n", current_floor);
        }

        // Passenger exits the elevator
        passengers[i].floor = current_floor;
    }

    // The elevator returns to the first floor
    current_floor = 1;
}

int main() {
    Passenger passengers[NUM_PASSENGERS];

    // Create the passengers
    for (int i = 0; i < NUM_PASSENGERS; i++) {
        passengers[i].name[0] = 'A' + i;
        passengers[i].floor = rand() % NUM_FLOORS + 1;
        passengers[i].destination = rand() % NUM_FLOORS + 1;
    }

    // Simulate the elevator
    simulate_elevator(passengers);

    return 0;
}