//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 4
#define MAX_PASSENGERS 10

typedef struct {
    int floor;
    int destination;
    int passenger_count;
} elevator;

elevator elevators[NUM_ELEVATORS];

void initialize_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].floor = 0;
        elevators[i].destination = 0;
        elevators[i].passenger_count = 0;
    }
}

void simulate_elevator_movement() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        if (elevators[i].destination!= elevators[i].floor) {
            if (elevators[i].destination > elevators[i].floor) {
                elevators[i].floor++;
            } else {
                elevators[i].floor--;
            }
        } else {
            elevators[i].destination = rand() % NUM_FLOORS;
        }
    }
}

void simulate_passenger_movement() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        if (elevators[i].passenger_count > 0) {
            if (elevators[i].destination == elevators[i].floor) {
                elevators[i].passenger_count = 0;
            }
        }
    }
}

void simulate_elevator_requests() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        if (elevators[i].passenger_count == 0) {
            int floor = rand() % NUM_FLOORS;
            elevators[i].destination = floor;
        }
    }
}

void print_elevator_status() {
    printf("\nElevator Status:\n");
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        printf("Elevator %d: Floor %d, Destination %d, Passengers %d\n", i + 1, elevators[i].floor, elevators[i].destination, elevators[i].passenger_count);
    }
}

int main() {
    srand(time(NULL));
    initialize_elevators();

    while (1) {
        simulate_elevator_movement();
        simulate_passenger_movement();
        simulate_elevator_requests();
        print_elevator_status();
        printf("\nPress enter to continue...\n");
        getchar();
    }

    return 0;
}