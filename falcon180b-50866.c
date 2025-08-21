//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 4
#define MAX_PASSENGERS 10
#define MAX_REQUESTS 1000

typedef struct {
    int id;
    int current_floor;
    int direction;
    int target_floor;
    int passengers;
} Elevator;

Elevator elevators[NUM_ELEVATORS];

int main() {
    srand(time(NULL));

    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].id = i + 1;
        elevators[i].current_floor = rand() % NUM_FLOORS + 1;
        elevators[i].direction = rand() % 2? 1 : -1;
        elevators[i].target_floor = 0;
        elevators[i].passengers = 0;
    }

    int requests_count = 0;
    while (requests_count < MAX_REQUESTS) {
        int elevator_id = rand() % NUM_ELEVATORS;
        Elevator* elevator = &elevators[elevator_id];

        int target_floor = rand() % NUM_FLOORS + 1;
        if (target_floor == elevator->current_floor) {
            continue;
        }

        if (elevator->direction == 1 && target_floor > elevator->current_floor) {
            elevator->target_floor = target_floor;
        } else if (elevator->direction == -1 && target_floor < elevator->current_floor) {
            elevator->target_floor = target_floor;
        }

        requests_count++;
    }

    for (int i = 0; i < NUM_ELEVATORS; i++) {
        Elevator* elevator = &elevators[i];

        int target_floor = elevator->target_floor;
        int distance = abs(elevator->current_floor - target_floor);
        int time = (int) (distance * 0.5 + 2.0);

        printf("Elevator %d: Current floor: %d, Target floor: %d, Time to reach: %d seconds\n", elevator->id, elevator->current_floor, target_floor, time);
    }

    return 0;
}