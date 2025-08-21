//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define MAX_PASSENGERS 10
#define SIMULATION_TIME 60

typedef struct {
    int id;
    int current_floor;
    int destination_floor;
    int num_passengers;
} elevator_t;

typedef struct {
    int id;
    int current_floor;
    int destination_floor;
} passenger_t;

elevator_t elevators[NUM_ELEVATORS];
passenger_t passengers[NUM_FLOORS * MAX_PASSENGERS];

void initialize_elevators() {
    int i;
    for (i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].id = i + 1;
        elevators[i].current_floor = 1;
        elevators[i].destination_floor = 0;
    }
}

void initialize_passengers() {
    int i, j;
    for (i = 0; i < NUM_FLOORS; i++) {
        for (j = 0; j < MAX_PASSENGERS; j++) {
            passengers[i * MAX_PASSENGERS + j].id = j + 1;
            passengers[i * MAX_PASSENGERS + j].current_floor = i;
            passengers[i * MAX_PASSENGERS + j].destination_floor = 0;
        }
    }
}

void simulate_elevator(int elevator_id) {
    int i;
    elevator_t *elevator = &elevators[elevator_id - 1];
    for (i = 0; i < NUM_FLOORS; i++) {
        if (passengers[i * MAX_PASSENGERS].destination_floor == i) {
            passengers[i * MAX_PASSENGERS + elevator->num_passengers - 1].current_floor = i;
        }
    }
    elevator->current_floor = elevator->destination_floor;
}

void simulate_passenger(int passenger_id) {
    int i;
    passenger_t *passenger = &passengers[passenger_id - 1];
    if (passenger->destination_floor!= passenger->current_floor) {
        for (i = 0; i < NUM_ELEVATORS; i++) {
            if (elevators[i].destination_floor == passenger->destination_floor) {
                simulate_elevator(i + 1);
            }
        }
    }
}

void main() {
    srand(time(NULL));
    initialize_elevators();
    initialize_passengers();
    int i, j;
    for (i = 0; i < NUM_ELEVATORS; i++) {
        for (j = 0; j < MAX_PASSENGERS; j++) {
            passengers[i * MAX_PASSENGERS + j].destination_floor = rand() % NUM_FLOORS + 1;
        }
    }
    for (i = 0; i < NUM_ELEVATORS; i++) {
        simulate_elevator(i + 1);
    }
    for (i = 0; i < NUM_ELEVATORS; i++) {
        for (j = 0; j < MAX_PASSENGERS; j++) {
            simulate_passenger(i * MAX_PASSENGERS + j);
        }
    }
}