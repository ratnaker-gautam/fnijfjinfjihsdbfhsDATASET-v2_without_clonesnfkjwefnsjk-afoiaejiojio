//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3

typedef struct {
    int current_floor;
    int destination_floor;
    bool going_up;
} elevator;

void init_elevator(elevator *e, int current_floor, int destination_floor) {
    e->current_floor = current_floor;
    e->destination_floor = destination_floor;
    e->going_up = destination_floor > current_floor;
}

void update_elevator(elevator *e) {
    if (e->current_floor == e->destination_floor) {
        return;
    }

    if (e->going_up) {
        e->current_floor++;
    } else {
        e->current_floor--;
    }
}

int main() {
    elevator elevators[NUM_ELEVATORS];

    for (int i = 0; i < NUM_ELEVATORS; i++) {
        init_elevator(&elevators[i], 0, rand() % NUM_FLOORS);
    }

    while (true) {
        for (int i = 0; i < NUM_ELEVATORS; i++) {
            update_elevator(&elevators[i]);
        }

        // Check if any elevators have reached their destination
        for (int i = 0; i < NUM_ELEVATORS; i++) {
            if (elevators[i].current_floor == elevators[i].destination_floor) {
                // Generate a new destination floor
                elevators[i].destination_floor = rand() % NUM_FLOORS;

                // Update the direction of the elevator
                elevators[i].going_up = elevators[i].destination_floor > elevators[i].current_floor;
            }
        }
    }

    return 0;
}