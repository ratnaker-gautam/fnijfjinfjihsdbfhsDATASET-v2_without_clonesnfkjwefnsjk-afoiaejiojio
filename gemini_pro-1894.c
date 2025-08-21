//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3

typedef struct {
    int floor;
    int direction;
    int passengers;
} Elevator;

Elevator elevators[NUM_ELEVATORS];

void initialize_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].floor = 0;
        elevators[i].direction = 1;
        elevators[i].passengers = 0;
    }
}

void move_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        if (elevators[i].direction == 1) {
            elevators[i].floor++;
        } else {
            elevators[i].floor--;
        }

        if (elevators[i].floor == 0) {
            elevators[i].direction = 1;
        } else if (elevators[i].floor == NUM_FLOORS - 1) {
            elevators[i].direction = -1;
        }
    }
}

void print_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        printf("Elevator %d: floor %d, direction %d, passengers %d\n", i, elevators[i].floor, elevators[i].direction, elevators[i].passengers);
    }
}

int main() {
    srand(time(NULL));

    initialize_elevators();

    while (1) {
        move_elevators();
        print_elevators();
        sleep(1);
    }

    return 0;
}