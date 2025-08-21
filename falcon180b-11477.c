//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define ELEVATOR_SPEED 1

typedef struct {
    int current_floor;
    int destination_floor;
    int direction;
} elevator_t;

elevator_t elevators[NUM_ELEVATORS];

void initialize_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = rand() % NUM_FLOORS;
        elevators[i].destination_floor = rand() % NUM_FLOORS;
        elevators[i].direction = 1;
    }
}

void move_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        if (elevators[i].current_floor == elevators[i].destination_floor) {
            elevators[i].destination_floor = rand() % NUM_FLOORS;
            elevators[i].direction = (elevators[i].direction == 1)? -1 : 1;
        }
        elevators[i].current_floor += elevators[i].direction * ELEVATOR_SPEED;
    }
}

int main() {
    srand(time(NULL));
    initialize_elevators();

    while (1) {
        system("clear");
        printf("Current state of elevators:\n");
        for (int i = 0; i < NUM_ELEVATORS; i++) {
            printf("Elevator %d: %d -> %d (%d)\n", i + 1, elevators[i].current_floor, elevators[i].destination_floor, elevators[i].direction);
        }
        move_elevators();
        sleep(1);
    }

    return 0;
}