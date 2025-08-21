//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define FLOORS 10
#define ELEVATORS 3

#define UP 1
#define DOWN -1
#define STILL 0

typedef struct {
    int floor;
    int direction;
    int passengers;
} Elevator;

Elevator elevators[ELEVATORS];

void init_elevators() {
    for (int i = 0; i < ELEVATORS; i++) {
        elevators[i].floor = 0;
        elevators[i].direction = STILL;
        elevators[i].passengers = 0;
    }
}

void move_elevators() {
    for (int i = 0; i < ELEVATORS; i++) {
        if (elevators[i].direction == UP) {
            elevators[i].floor++;
        } else if (elevators[i].direction == DOWN) {
            elevators[i].floor--;
        }
    }
}

void print_elevators() {
    for (int i = 0; i < ELEVATORS; i++) {
        printf("Elevator %d: floor %d, direction %d, passengers %d\n", i, elevators[i].floor, elevators[i].direction, elevators[i].passengers);
    }
}

int main() {
    srand(time(NULL));

    init_elevators();

    while (1) {
        move_elevators();
        print_elevators();

        // Sleep for a random amount of time
        sleep(rand() % 10);
    }

    return 0;
}