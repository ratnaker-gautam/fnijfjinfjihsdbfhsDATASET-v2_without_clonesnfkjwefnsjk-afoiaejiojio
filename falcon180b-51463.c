//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define MAX_PASSENGERS 10
#define MAX_DESTINATIONS 10

typedef struct {
    int floor;
    int destination;
    int passenger_count;
} Passenger;

typedef struct {
    int current_floor;
    int destination_floor;
    int passenger_count;
} Elevator;

Elevator elevators[NUM_ELEVATORS];
Passenger passengers[MAX_PASSENGERS];

void initialize_elevators() {
    int i;
    for (i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = 0;
        elevators[i].destination_floor = 0;
        elevators[i].passenger_count = 0;
    }
}

void initialize_passengers() {
    int i;
    for (i = 0; i < MAX_PASSENGERS; i++) {
        passengers[i].floor = rand() % NUM_FLOORS;
        passengers[i].destination = rand() % NUM_FLOORS;
        passengers[i].passenger_count = rand() % MAX_DESTINATIONS + 1;
    }
}

void simulate_elevator_movement() {
    int i;
    for (i = 0; i < NUM_ELEVATORS; i++) {
        if (elevators[i].passenger_count > 0) {
            if (elevators[i].current_floor == elevators[i].destination_floor) {
                printf("Elevator %d has reached floor %d.\n", i+1, elevators[i].destination_floor);
                elevators[i].passenger_count = 0;
            } else if (elevators[i].current_floor < elevators[i].destination_floor) {
                elevators[i].current_floor++;
            } else {
                elevators[i].current_floor--;
            }
        } else {
            int j;
            for (j = 0; j < MAX_PASSENGERS; j++) {
                if (passengers[j].floor == elevators[i].current_floor && passengers[j].destination == elevators[i].destination_floor) {
                    elevators[i].passenger_count = passengers[j].passenger_count;
                    elevators[i].destination_floor = passengers[j].destination;
                    break;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initialize_elevators();
    initialize_passengers();

    while (1) {
        simulate_elevator_movement();
        printf("\n");
        sleep(1);
    }

    return 0;
}