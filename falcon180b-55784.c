//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3

typedef struct {
    int current_floor;
    int destination_floor;
    int direction;
} elevator_t;

elevator_t elevators[NUM_ELEVATORS];

void initialize_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = 0;
        elevators[i].destination_floor = 0;
        elevators[i].direction = 0;
    }
}

void move_elevator(int elevator_num, int direction) {
    if (elevators[elevator_num].current_floor + direction < 0 || elevators[elevator_num].current_floor + direction >= NUM_FLOORS) {
        return;
    }
    elevators[elevator_num].current_floor += direction;
}

void request_elevator(int elevator_num, int destination_floor) {
    elevators[elevator_num].destination_floor = destination_floor;
    elevators[elevator_num].direction = (elevators[elevator_num].current_floor < destination_floor)? 1 : -1;
}

void simulate_elevator(int elevator_num) {
    if (elevators[elevator_num].destination_floor!= 0) {
        move_elevator(elevator_num, elevators[elevator_num].direction);
        if (elevators[elevator_num].current_floor == elevators[elevator_num].destination_floor) {
            elevators[elevator_num].destination_floor = 0;
        }
    }
}

int main() {
    srand(time(NULL));
    initialize_elevators();

    int elevator_num = rand() % NUM_ELEVATORS;
    int destination_floor = rand() % NUM_FLOORS;
    request_elevator(elevator_num, destination_floor);

    while (1) {
        printf("Elevator %d is at floor %d and is going to floor %d\n", elevator_num, elevators[elevator_num].current_floor, elevators[elevator_num].destination_floor);
        simulate_elevator(elevator_num);
        printf("\n");
    }

    return 0;
}