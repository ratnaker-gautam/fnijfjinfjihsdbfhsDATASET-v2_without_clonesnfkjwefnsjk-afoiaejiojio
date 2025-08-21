//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define MAX_WAIT_TIME 10

struct elevator {
    int current_floor;
    int destination_floor;
    int moving;
    int wait_time;
};

struct elevator elevators[NUM_ELEVATORS];

void init_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = 0;
        elevators[i].destination_floor = 0;
        elevators[i].moving = 0;
        elevators[i].wait_time = 0;
    }
}

void move_elevator(int elevator_num, int direction) {
    if (direction == 1) {
        elevators[elevator_num].current_floor++;
    } else {
        elevators[elevator_num].current_floor--;
    }
    elevators[elevator_num].wait_time++;
}

void request_elevator(int elevator_num, int destination_floor) {
    elevators[elevator_num].destination_floor = destination_floor;
    elevators[elevator_num].moving = 1;
}

void simulate_elevators() {
    srand(time(NULL));
    int current_floor = rand() % NUM_FLOORS;
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = current_floor;
    }

    while (1) {
        for (int i = 0; i < NUM_ELEVATORS; i++) {
            if (elevators[i].moving == 0) {
                int wait_time = rand() % MAX_WAIT_TIME;
                elevators[i].wait_time = wait_time;
                if (wait_time == 0) {
                    int destination_floor = rand() % NUM_FLOORS;
                    request_elevator(i, destination_floor);
                }
            } else {
                if (elevators[i].current_floor == elevators[i].destination_floor) {
                    elevators[i].moving = 0;
                    elevators[i].wait_time = 0;
                } else if (elevators[i].current_floor < elevators[i].destination_floor) {
                    move_elevator(i, 1);
                } else {
                    move_elevator(i, -1);
                }
            }
        }
    }
}

int main() {
    init_elevators();
    simulate_elevators();
    return 0;
}