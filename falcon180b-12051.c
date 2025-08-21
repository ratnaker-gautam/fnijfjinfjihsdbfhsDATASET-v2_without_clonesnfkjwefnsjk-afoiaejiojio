//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3

struct elevator {
    int current_floor;
    int destination_floor;
    int direction;
};

struct elevator elevators[NUM_ELEVATORS];

void initialize_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = 1;
        elevators[i].destination_floor = 0;
        elevators[i].direction = 1;
    }
}

void simulate_elevator_movement() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        int current_floor = elevators[i].current_floor;
        int destination_floor = elevators[i].destination_floor;
        int direction = elevators[i].direction;

        if (current_floor == destination_floor) {
            elevators[i].destination_floor = 0;
            direction = 1;
        } else if (current_floor < destination_floor) {
            current_floor++;
        } else {
            current_floor--;
        }

        elevators[i].current_floor = current_floor;
        elevators[i].destination_floor = destination_floor;
        elevators[i].direction = direction;

        printf("Elevator %d is on floor %d, going to floor %d.\n", i + 1, current_floor, destination_floor);
    }
}

int main() {
    srand(time(NULL));

    initialize_elevators();

    while (1) {
        simulate_elevator_movement();
        printf("\n");
        sleep(1);
    }

    return 0;
}