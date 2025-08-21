//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define MAX_PASSENGERS 10

enum {
    IDLE,
    MOVING,
    OPEN_DOORS,
    CLOSE_DOORS
};

struct elevator {
    int floor;
    int direction;
    int status;
    int passengers;
};

struct elevator elevators[NUM_ELEVATORS];

void init_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].floor = rand() % NUM_FLOORS;
        elevators[i].direction = 0;
        elevators[i].status = IDLE;
        elevators[i].passengers = 0;
    }
}

void simulate_elevator(int elevator_num) {
    if (elevators[elevator_num].status == IDLE) {
        elevators[elevator_num].status = OPEN_DOORS;
    } else if (elevators[elevator_num].status == OPEN_DOORS) {
        elevators[elevator_num].status = CLOSE_DOORS;
    } else if (elevators[elevator_num].status == CLOSE_DOORS) {
        elevators[elevator_num].direction = (elevators[elevator_num].direction + 1) % 2;
        elevators[elevator_num].status = MOVING;
    } else if (elevators[elevator_num].status == MOVING) {
        elevators[elevator_num].floor += (elevators[elevator_num].direction == 0)? 1 : -1;
        if (elevators[elevator_num].floor == elevators[elevator_num].direction) {
            elevators[elevator_num].status = OPEN_DOORS;
        }
    }
}

void update_elevators() {
    time_t now = time(NULL);
    srand(now);

    for (int i = 0; i < NUM_ELEVATORS; i++) {
        simulate_elevator(i);
    }
}

int main() {
    init_elevators();

    while (1) {
        update_elevators();
        for (int i = 0; i < NUM_ELEVATORS; i++) {
            printf("Elevator %d: Floor %d, Direction %d, Status %d, Passengers %d\n", i + 1, elevators[i].floor, elevators[i].direction, elevators[i].status, elevators[i].passengers);
        }
        sleep(1);
    }

    return 0;
}