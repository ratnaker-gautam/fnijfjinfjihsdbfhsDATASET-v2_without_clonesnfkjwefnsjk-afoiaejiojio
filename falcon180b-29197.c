//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3

struct elevator {
    int current_floor;
    int destination_floor;
    int direction;
};

void initialize_elevators(struct elevator elevators[NUM_ELEVATORS]) {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = rand() % NUM_FLOORS;
        elevators[i].destination_floor = rand() % NUM_FLOORS;
        elevators[i].direction = rand() % 2? 1 : -1;
    }
}

void move_elevator(struct elevator* elevator) {
    elevator->current_floor += elevator->direction;
    if (elevator->current_floor == elevator->destination_floor) {
        elevator->direction = rand() % 2? 1 : -1;
        elevator->destination_floor = rand() % NUM_FLOORS;
    }
}

int main() {
    srand(time(NULL));

    struct elevator elevators[NUM_ELEVATORS];
    initialize_elevators(elevators);

    while (1) {
        system("clear");
        for (int i = 0; i < NUM_ELEVATORS; i++) {
            printf("Elevator %d: ", i + 1);
            for (int j = 1; j <= NUM_FLOORS; j++) {
                if (elevators[i].current_floor == j) {
                    printf("*");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
        sleep(1);
        for (int i = 0; i < NUM_ELEVATORS; i++) {
            move_elevator(&elevators[i]);
        }
    }

    return 0;
}