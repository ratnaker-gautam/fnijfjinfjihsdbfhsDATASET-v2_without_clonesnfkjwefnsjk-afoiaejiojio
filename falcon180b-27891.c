//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 4

enum {
    UP,
    DOWN,
    IDLE,
    STOPPED
};

struct elevator {
    int floor;
    int direction;
    int status;
};

void init_elevators(struct elevator* elevators) {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].floor = rand() % NUM_FLOORS;
        elevators[i].direction = IDLE;
        elevators[i].status = STOPPED;
    }
}

void simulate_elevator_movement(struct elevator* elevators, int num_passengers) {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        if (elevators[i].status == STOPPED) {
            int destination_floor = rand() % NUM_FLOORS;
            if (destination_floor > elevators[i].floor) {
                elevators[i].direction = UP;
            } else if (destination_floor < elevators[i].floor) {
                elevators[i].direction = DOWN;
            }
        } else if (elevators[i].status == UP) {
            elevators[i].floor++;
            if (elevators[i].floor == elevators[i].direction) {
                elevators[i].direction = DOWN;
            }
        } else if (elevators[i].status == DOWN) {
            elevators[i].floor--;
            if (elevators[i].floor == elevators[i].direction) {
                elevators[i].direction = UP;
            }
        }
        if (elevators[i].status == IDLE) {
            for (int j = 0; j < num_passengers; j++) {
                int passenger_floor = rand() % NUM_FLOORS;
                if (passenger_floor == elevators[i].floor) {
                    elevators[i].status = STOPPED;
                    printf("Elevator %d has stopped at floor %d to pick up a passenger.\n", i + 1, elevators[i].floor);
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    struct elevator elevators[NUM_ELEVATORS];
    init_elevators(elevators);
    int num_passengers = rand() % 10 + 1;
    printf("There are %d passengers in the building.\n", num_passengers);
    simulate_elevator_movement(elevators, num_passengers);
    return 0;
}