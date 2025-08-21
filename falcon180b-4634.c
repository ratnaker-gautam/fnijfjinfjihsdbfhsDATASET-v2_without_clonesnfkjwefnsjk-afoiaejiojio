//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 20
#define NUM_ELEVATORS 5
#define ELEVATOR_SPEED 1
#define NUM_PASSENGERS 50

int floors[NUM_FLOORS];
int elevators[NUM_ELEVATORS];
int passengers[NUM_PASSENGERS];

void init_floors() {
    for (int i = 0; i < NUM_FLOORS; i++) {
        floors[i] = rand() % NUM_FLOORS;
    }
}

void init_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i] = rand() % NUM_FLOORS;
    }
}

void init_passengers() {
    for (int i = 0; i < NUM_PASSENGERS; i++) {
        passengers[i] = rand() % NUM_FLOORS;
    }
}

void move_elevator(int elevator_id, int direction) {
    int current_floor = elevators[elevator_id];
    if (direction == 1 && current_floor < NUM_FLOORS - 1) {
        current_floor++;
    } else if (direction == -1 && current_floor > 0) {
        current_floor--;
    }
    elevators[elevator_id] = current_floor;
}

int main() {
    srand(time(NULL));
    init_floors();
    init_elevators();
    init_passengers();

    while (1) {
        for (int i = 0; i < NUM_ELEVATORS; i++) {
            int elevator_floor = elevators[i];
            int elevator_direction = rand() % 2? 1 : -1;
            move_elevator(i, elevator_direction);

            int num_passengers = 0;
            for (int j = 0; j < NUM_PASSENGERS; j++) {
                if (passengers[j] == elevator_floor) {
                    num_passengers++;
                }
            }

            if (num_passengers > 0) {
                printf("Elevator %d is at floor %d with %d passengers.\n", i, elevator_floor, num_passengers);
            } else {
                printf("Elevator %d is at floor %d with no passengers.\n", i, elevator_floor);
            }
        }
    }

    return 0;
}