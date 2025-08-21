//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_PASSENGERS 20
#define NUM_ELEVATORS 3
#define MAX_WEIGHT 1000

struct elevator {
    int current_floor;
    int direction;
    int destination_floor;
    int weight;
};

struct passenger {
    int origin_floor;
    int destination_floor;
};

struct elevator elevators[NUM_ELEVATORS];
struct passenger passengers[NUM_PASSENGERS];

int main() {
    srand(time(NULL));
    int i, j;
    for (i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = rand() % NUM_FLOORS;
        elevators[i].direction = rand() % 2;
        elevators[i].destination_floor = rand() % NUM_FLOORS;
        elevators[i].weight = 0;
    }

    for (i = 0; i < NUM_PASSENGERS; i++) {
        passengers[i].origin_floor = rand() % NUM_FLOORS;
        passengers[i].destination_floor = rand() % NUM_FLOORS;
    }

    int elevator_index = 0;
    while (1) {
        for (i = 0; i < NUM_ELEVATORS; i++) {
            if (elevators[i].weight < MAX_WEIGHT) {
                elevator_index = i;
                break;
            }
        }

        if (elevator_index == -1) {
            printf("All elevators are full!\n");
            continue;
        }

        for (j = 0; j < NUM_PASSENGERS; j++) {
            if (passengers[j].origin_floor == elevators[elevator_index].current_floor &&
                passengers[j].destination_floor == elevators[elevator_index].destination_floor) {
                elevators[elevator_index].weight += 80;
                elevators[elevator_index].destination_floor = passengers[j].destination_floor;
                break;
            }
        }

        if (j == NUM_PASSENGERS) {
            elevators[elevator_index].current_floor = elevators[elevator_index].destination_floor;
        }
    }

    return 0;
}