//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 20
#define MAX_ELEVATORS 4

typedef struct {
    int floor;
    int direction;
    int target_floor;
} Elevator;

Elevator elevators[MAX_ELEVATORS];

void initialize_elevators() {
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        elevators[i].floor = rand() % MAX_FLOORS + 1;
        elevators[i].direction = rand() % 2;
        elevators[i].target_floor = 0;
    }
}

void move_elevator(Elevator *elevator) {
    if (elevator->direction == 0) {
        elevator->floor++;
    } else {
        elevator->floor--;
    }
}

int main() {
    srand(time(NULL));
    initialize_elevators();

    while (1) {
        for (int i = 0; i < MAX_ELEVATORS; i++) {
            Elevator *elevator = &elevators[i];
            int target_floor = elevator->target_floor;

            if (target_floor!= 0) {
                if (elevator->direction == 0 && elevator->floor > target_floor) {
                    elevator->floor--;
                } else if (elevator->direction == 1 && elevator->floor < target_floor) {
                    elevator->floor++;
                } else {
                    elevator->target_floor = 0;
                }
            } else {
                int passenger_floor = rand() % MAX_FLOORS + 1;
                if (passenger_floor!= elevator->floor) {
                    elevator->target_floor = passenger_floor;
                }
            }

            move_elevator(elevator);

            printf("Elevator %d is on floor %d and moving %s.\n", i + 1, elevator->floor, elevator->direction == 0? "up" : "down");
        }

        usleep(100000);
    }

    return 0;
}