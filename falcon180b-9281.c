//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define MAX_PASSENGERS 20
#define MAX_WAIT_TIME 30

typedef struct {
    int floor;
    int direction; // 1 = up, -1 = down
    int wait_time;
    int num_passengers;
} Elevator;

void initialize_elevators(Elevator elevators[], int num_elevators) {
    for (int i = 0; i < num_elevators; i++) {
        elevators[i].floor = rand() % NUM_FLOORS;
        elevators[i].direction = rand() % 2; // 0 or 1
        elevators[i].wait_time = MAX_WAIT_TIME;
        elevators[i].num_passengers = 0;
    }
}

void simulate_elevators(Elevator elevators[], int num_elevators, int num_passengers) {
    int current_time = 0;
    while (current_time < num_passengers * MAX_WAIT_TIME) {
        for (int i = 0; i < num_elevators; i++) {
            if (elevators[i].num_passengers < MAX_PASSENGERS) {
                if (elevators[i].direction == 1) {
                    elevators[i].floor++;
                } else {
                    elevators[i].floor--;
                }
                elevators[i].wait_time--;
                current_time++;
            } else {
                elevators[i].wait_time = MAX_WAIT_TIME;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Elevator elevators[NUM_FLOORS];
    initialize_elevators(elevators, NUM_FLOORS);
    int num_passengers = rand() % MAX_PASSENGERS;
    simulate_elevators(elevators, NUM_FLOORS, num_passengers);
    return 0;
}