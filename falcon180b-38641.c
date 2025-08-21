//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 20
#define NUM_ELEVATORS 4
#define MAX_PASSENGERS 8

typedef struct {
    int dest_floor;
    int current_floor;
    int num_passengers;
} Elevator;

Elevator elevators[NUM_ELEVATORS];
int passenger_count[NUM_ELEVATORS];
int elevator_count;

void init_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].dest_floor = rand() % NUM_FLOORS + 1;
        elevators[i].current_floor = rand() % NUM_FLOORS + 1;
        elevators[i].num_passengers = 0;
        passenger_count[i] = 0;
    }
    elevator_count = NUM_ELEVATORS;
}

void move_elevators() {
    for (int i = 0; i < elevator_count; i++) {
        if (elevators[i].dest_floor!= elevators[i].current_floor) {
            if (elevators[i].dest_floor > elevators[i].current_floor) {
                elevators[i].current_floor++;
            } else {
                elevators[i].current_floor--;
            }
        }
    }
}

void add_passenger(int elevator_num) {
    if (passenger_count[elevator_num] < MAX_PASSENGERS) {
        passenger_count[elevator_num]++;
    }
}

void remove_passenger(int elevator_num) {
    if (passenger_count[elevator_num] > 0) {
        passenger_count[elevator_num]--;
    }
}

int main() {
    srand(time(NULL));
    init_elevators();

    while (1) {
        move_elevators();
        for (int i = 0; i < elevator_count; i++) {
            if (passenger_count[i] > 0) {
                printf("Elevator %d has %d passengers and is currently on floor %d\n", i+1, passenger_count[i], elevators[i].current_floor);
            }
        }
        printf("\n");
        fflush(stdout);
        sleep(1);
    }

    return 0;
}