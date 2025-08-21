//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define MAX_PASSENGERS 10

typedef struct {
    int current_floor;
    int target_floor;
    int direction;
} elevator_t;

elevator_t elevators[NUM_ELEVATORS];

void init_elevators() {
    int i;
    for (i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = rand() % NUM_FLOORS;
        elevators[i].target_floor = rand() % NUM_FLOORS;
        elevators[i].direction = rand() % 2; // 0 for up, 1 for down
    }
}

int get_num_passengers(int floor) {
    return rand() % MAX_PASSENGERS;
}

void move_elevator(int elevator_num) {
    if (elevators[elevator_num].current_floor == elevators[elevator_num].target_floor) {
        int wait_time = rand() % 5; // wait between 0 and 4 seconds
        printf("Elevator %d is waiting on floor %d for %d seconds...\n", elevator_num + 1, elevators[elevator_num].current_floor, wait_time);
        sleep(wait_time);
        elevators[elevator_num].target_floor = rand() % NUM_FLOORS;
        elevators[elevator_num].direction = rand() % 2;
    } else if (elevators[elevator_num].direction == 0) {
        elevators[elevator_num].current_floor++;
    } else {
        elevators[elevator_num].current_floor--;
    }
    printf("Elevator %d is moving from floor %d to floor %d...\n", elevator_num + 1, elevators[elevator_num].current_floor, elevators[elevator_num].target_floor);
    sleep(1); // simulate the time it takes to move between floors
}

int main() {
    srand(time(NULL));
    init_elevators();

    while (1) {
        printf("Current status:\n");
        int i;
        for (i = 0; i < NUM_ELEVATORS; i++) {
            printf("Elevator %d is on floor %d going to floor %d with %d passengers.\n", i + 1, elevators[i].current_floor, elevators[i].target_floor, get_num_passengers(elevators[i].current_floor));
        }
        sleep(5); // update status every 5 seconds
    }

    return 0;
}