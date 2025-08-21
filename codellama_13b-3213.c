//Code Llama-13B DATASET v1.0 Category: Elevator Simulation ; Style: shape shifting
/*
 * Elevator Simulation - Shape Shifting Style
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define MAX_ELEVATORS 5
#define MAX_CAPACITY 10

typedef struct {
    int current_floor;
    int destination_floor;
    int capacity;
    int passengers;
} Elevator;

void init_elevator(Elevator *elevator) {
    elevator->current_floor = 1;
    elevator->destination_floor = 1;
    elevator->capacity = MAX_CAPACITY;
    elevator->passengers = 0;
}

void update_elevator(Elevator *elevator) {
    if (elevator->current_floor == elevator->destination_floor) {
        elevator->passengers = 0;
    } else {
        elevator->current_floor += (elevator->destination_floor > elevator->current_floor) ? 1 : -1;
    }
}

int main() {
    srand(time(NULL));

    Elevator elevators[MAX_ELEVATORS];
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        init_elevator(&elevators[i]);
    }

    while (1) {
        for (int i = 0; i < MAX_ELEVATORS; i++) {
            update_elevator(&elevators[i]);
        }

        for (int i = 0; i < NUM_FLOORS; i++) {
            int passengers = rand() % MAX_CAPACITY;
            for (int j = 0; j < MAX_ELEVATORS; j++) {
                if (elevators[j].passengers < passengers) {
                    elevators[j].passengers += passengers;
                }
            }
        }

        for (int i = 0; i < MAX_ELEVATORS; i++) {
            printf("Elevator %d: current_floor = %d, destination_floor = %d, capacity = %d, passengers = %d\n", i, elevators[i].current_floor, elevators[i].destination_floor, elevators[i].capacity, elevators[i].passengers);
        }
    }

    return 0;
}