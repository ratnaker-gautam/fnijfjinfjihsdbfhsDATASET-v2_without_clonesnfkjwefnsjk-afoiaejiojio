//Code Llama-13B DATASET v1.0 Category: Elevator Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 10
#define MAX_ELEVATORS 5

typedef struct {
    int floor;
    int direction;
    int elevator_id;
} Elevator;

void simulate_elevator(Elevator *elevators, int num_elevators, int num_floors) {
    srand(time(NULL));
    for (int i = 0; i < num_floors; i++) {
        int direction = rand() % 2;
        int elevator_id = rand() % num_elevators;
        elevators[elevator_id].floor = i;
        elevators[elevator_id].direction = direction;
    }
    while (1) {
        for (int i = 0; i < num_elevators; i++) {
            Elevator *elevator = &elevators[i];
            if (elevator->direction == 0) {
                elevator->floor--;
            } else {
                elevator->floor++;
            }
        }
        for (int i = 0; i < num_elevators; i++) {
            Elevator *elevator = &elevators[i];
            if (elevator->floor < 0) {
                elevator->floor = 0;
                elevator->direction = 1;
            } else if (elevator->floor > num_floors - 1) {
                elevator->floor = num_floors - 1;
                elevator->direction = 0;
            }
        }
        for (int i = 0; i < num_elevators; i++) {
            Elevator *elevator = &elevators[i];
            printf("Elevator %d is at floor %d and moving %s\n", elevator->elevator_id, elevator->floor, elevator->direction ? "down" : "up");
        }
        sleep(1);
    }
}

int main() {
    Elevator elevators[MAX_ELEVATORS];
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        elevators[i].elevator_id = i;
        elevators[i].floor = 0;
        elevators[i].direction = 1;
    }
    simulate_elevator(elevators, MAX_ELEVATORS, MAX_FLOORS);
    return 0;
}