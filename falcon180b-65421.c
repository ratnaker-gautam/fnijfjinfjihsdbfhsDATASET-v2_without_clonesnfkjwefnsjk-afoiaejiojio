//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define MAX_PASSENGERS 10
#define MAX_WAIT_TIME 10

struct elevator {
    int current_floor;
    int direction;
    int wait_time;
};

struct elevator elevators[NUM_ELEVATORS];

void initialize_elevators() {
    int i;
    for (i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = 1;
        elevators[i].direction = 1;
        elevators[i].wait_time = 0;
    }
}

void move_elevator(int elevator_number, int destination_floor) {
    int i;
    for (i = 0; i < NUM_ELEVATORS; i++) {
        if (elevators[i].current_floor == destination_floor && elevators[i].direction == 1) {
            elevators[i].current_floor--;
        } else if (elevators[i].current_floor == destination_floor && elevators[i].direction == -1) {
            elevators[i].current_floor++;
        }
    }
}

void simulate_elevator_movement() {
    int i;
    for (i = 0; i < NUM_ELEVATORS; i++) {
        if (elevators[i].wait_time > 0) {
            elevators[i].wait_time--;
        } else {
            int random_floor = rand() % NUM_FLOORS + 1;
            int random_direction = rand() % 2;
            move_elevator(i, random_floor);
            elevators[i].direction = random_direction;
            elevators[i].wait_time = rand() % MAX_WAIT_TIME + 1;
        }
    }
}

void print_elevator_status() {
    int i;
    for (i = 0; i < NUM_ELEVATORS; i++) {
        printf("Elevator %d is on floor %d moving %s\n", i + 1, elevators[i].current_floor, elevators[i].direction == 1? "up" : "down");
    }
}

int main() {
    srand(time(NULL));
    initialize_elevators();
    int num_passengers = 0;
    while (num_passengers < MAX_PASSENGERS) {
        simulate_elevator_movement();
        print_elevator_status();
        printf("Press enter to call an elevator...\n");
        getchar();
        num_passengers++;
    }
    return 0;
}