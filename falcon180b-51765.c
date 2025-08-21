//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 4

typedef struct {
    int current_floor;
    int destination_floor;
    int direction;
    int status;
} Elevator;

Elevator elevators[NUM_ELEVATORS];
int num_requests;

void initialize_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = 0;
        elevators[i].destination_floor = 0;
        elevators[i].direction = 0;
        elevators[i].status = 0;
    }
}

void request_elevator(int floor, int destination_floor) {
    num_requests++;
    elevators[num_requests % NUM_ELEVATORS].current_floor = floor;
    elevators[num_requests % NUM_ELEVATORS].destination_floor = destination_floor;
    elevators[num_requests % NUM_ELEVATORS].direction = 1;
    elevators[num_requests % NUM_ELEVATORS].status = 1;
}

void move_elevator(Elevator *elevator) {
    if (elevator->current_floor == elevator->destination_floor) {
        elevator->status = 0;
        return;
    }

    if (elevator->direction == 1) {
        elevator->current_floor++;
    } else {
        elevator->current_floor--;
    }
}

int main() {
    srand(time(NULL));

    initialize_elevators();

    while (1) {
        for (int i = 0; i < NUM_ELEVATORS; i++) {
            if (elevators[i].status == 1) {
                move_elevator(&elevators[i]);
            }
        }

        if (num_requests > 0) {
            int index = rand() % NUM_ELEVATORS;
            while (elevators[index].status == 1) {
                index = rand() % NUM_ELEVATORS;
            }
            request_elevator(elevators[index].current_floor, elevators[index].destination_floor);
        }

        printf("Current status:\n");
        for (int i = 0; i < NUM_ELEVATORS; i++) {
            if (elevators[i].status == 1) {
                printf("Elevator %d: Going %s from floor %d to floor %d\n", i + 1, elevators[i].direction == 1? "up" : "down", elevators[i].current_floor, elevators[i].destination_floor);
            } else {
                printf("Elevator %d: Idle\n", i + 1);
            }
        }

        printf("\n");
        sleep(1);
    }

    return 0;
}