//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BUILDING_HEIGHT 10
#define NUM_ELEVATORS 3
#define MAX_PASSENGERS 10
#define MAX_DEMAND 100

typedef struct {
    int current_floor;
    int destination_floor;
    int elevator_id;
} Passenger;

typedef struct {
    int current_floor;
    int destination_floor;
    int num_passengers;
} Elevator;

Elevator elevators[NUM_ELEVATORS];
Passenger passengers[MAX_PASSENGERS];

void initialize_elevators() {
    int i;
    for (i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = 1;
        elevators[i].destination_floor = 0;
        elevators[i].num_passengers = 0;
    }
}

void generate_passengers() {
    int i;
    for (i = 0; i < MAX_PASSENGERS; i++) {
        passengers[i].current_floor = rand() % BUILDING_HEIGHT + 1;
        passengers[i].destination_floor = rand() % BUILDING_HEIGHT + 1;
        passengers[i].elevator_id = rand() % NUM_ELEVATORS;
    }
}

void update_elevator_status() {
    int i;
    for (i = 0; i < NUM_ELEVATORS; i++) {
        if (elevators[i].num_passengers == 0) {
            elevators[i].current_floor = 1;
        } else {
            elevators[i].current_floor = elevators[i].destination_floor;
        }
    }
}

void move_passengers() {
    int i;
    for (i = 0; i < MAX_PASSENGERS; i++) {
        if (passengers[i].elevator_id == -1) {
            int j;
            for (j = 0; j < NUM_ELEVATORS; j++) {
                if (elevators[j].num_passengers < MAX_PASSENGERS) {
                    elevators[j].num_passengers++;
                    elevators[j].destination_floor = passengers[i].destination_floor;
                    passengers[i].elevator_id = j;
                    break;
                }
            }
        } else if (elevators[passengers[i].elevator_id].current_floor == passengers[i].destination_floor) {
            elevators[passengers[i].elevator_id].num_passengers--;
            passengers[i].elevator_id = -1;
        }
    }
}

void main() {
    srand(time(NULL));
    initialize_elevators();
    generate_passengers();
    while (1) {
        update_elevator_status();
        move_passengers();
        printf("Current floor: %d\n", elevators[0].current_floor);
        printf("Number of passengers: %d\n", elevators[0].num_passengers);
        printf("-------------------------------------------------\n");
        sleep(1);
    }
}