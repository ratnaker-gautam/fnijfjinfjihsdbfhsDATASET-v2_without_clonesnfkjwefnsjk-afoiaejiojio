//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 4
#define MAX_PASSENGERS 10

struct elevator {
    int current_floor;
    int destination_floor;
    int num_passengers;
    int direction;
};

int main() {
    struct elevator elevators[NUM_ELEVATORS];
    int passengers[NUM_FLOORS];
    int num_elevators_moving = 0;
    int current_time = 0;
    int elevator_to_move = -1;

    srand(time(0));

    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = rand() % NUM_FLOORS;
        elevators[i].destination_floor = rand() % NUM_FLOORS;
        elevators[i].num_passengers = 0;
        elevators[i].direction = rand() % 2? 1 : -1;
    }

    while (1) {
        current_time++;

        if (num_elevators_moving == 0) {
            elevator_to_move = rand() % NUM_ELEVATORS;
            num_elevators_moving++;
        }

        if (elevators[elevator_to_move].current_floor == elevators[elevator_to_move].destination_floor) {
            num_elevators_moving--;
            continue;
        }

        if (elevators[elevator_to_move].direction == 1) {
            elevators[elevator_to_move].current_floor++;
        } else {
            elevators[elevator_to_move].current_floor--;
        }

        if (elevators[elevator_to_move].current_floor == elevators[elevator_to_move].destination_floor) {
            num_elevators_moving--;
            continue;
        }

        for (int i = 0; i < NUM_FLOORS; i++) {
            if (i == elevators[elevator_to_move].current_floor) {
                continue;
            }

            if (passengers[i] > 0) {
                if (elevators[elevator_to_move].direction == 1 && i > elevators[elevator_to_move].current_floor) {
                    elevators[elevator_to_move].destination_floor = i;
                    num_elevators_moving--;
                    break;
                } else if (elevators[elevator_to_move].direction == -1 && i < elevators[elevator_to_move].current_floor) {
                    elevators[elevator_to_move].destination_floor = i;
                    num_elevators_moving--;
                    break;
                }
            }
        }
    }

    return 0;
}