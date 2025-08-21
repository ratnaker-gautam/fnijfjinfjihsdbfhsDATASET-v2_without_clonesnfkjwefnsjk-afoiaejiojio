//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define CAPACITY 10

typedef struct {
    int current_floor;
    int target_floor;
    int direction;
} elevator_t;

elevator_t elevators[NUM_ELEVATORS];

void init_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = rand() % NUM_FLOORS;
        elevators[i].target_floor = rand() % NUM_FLOORS;
        elevators[i].direction = rand() % 2? 1 : -1;
    }
}

void move_elevator(int elevator_num) {
    if (elevators[elevator_num].current_floor == elevators[elevator_num].target_floor) {
        int wait_time = rand() % 5 + 1;
        printf("Elevator %d is waiting on floor %d for %d seconds.\n", elevator_num + 1, elevators[elevator_num].current_floor, wait_time);
        sleep(wait_time);
        elevators[elevator_num].target_floor = rand() % NUM_FLOORS;
    } else if (elevators[elevator_num].direction == 1) {
        elevators[elevator_num].current_floor++;
    } else {
        elevators[elevator_num].current_floor--;
    }
}

void simulate_elevators() {
    int num_requests = 0;
    while (num_requests < 20) {
        int floor = rand() % NUM_FLOORS;
        int elevator_num = rand() % NUM_ELEVATORS;
        while (elevators[elevator_num].current_floor!= floor && elevators[elevator_num].current_floor!= (floor - 1) && elevators[elevator_num].current_floor!= (floor + 1)) {
            move_elevator(elevator_num);
        }
        if (elevators[elevator_num].current_floor == floor) {
            printf("Elevator %d has arrived on floor %d.\n", elevator_num + 1, floor);
            num_requests++;
        }
    }
}

int main() {
    srand(time(NULL));
    init_elevators();
    simulate_elevators();
    return 0;
}