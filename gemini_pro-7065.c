//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 2

typedef struct {
    int current_floor;
    int destination_floor;
    int direction; // 1 for up, -1 for down
} Elevator;

Elevator elevators[NUM_ELEVATORS];

void init_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = 0;
        elevators[i].destination_floor = -1;
        elevators[i].direction = 1;
    }
}

void print_elevator_status() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        printf("Elevator %d: current floor %d, destination floor %d, direction %d\n", i, elevators[i].current_floor, elevators[i].destination_floor, elevators[i].direction);
    }
}

void move_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        if (elevators[i].destination_floor == -1) {
            continue;
        }

        if (elevators[i].current_floor < elevators[i].destination_floor) {
            elevators[i].current_floor++;
        } else if (elevators[i].current_floor > elevators[i].destination_floor) {
            elevators[i].current_floor--;
        } else {
            elevators[i].destination_floor = -1;
        }
    }
}

int main() {
    init_elevators();

    while (1) {
        print_elevator_status();
        move_elevators();

        sleep(1);
    }

    return 0;
}