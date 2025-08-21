//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define ELEVATOR_SPEED 1

typedef struct {
    int current_floor;
    int destination_floor;
    int direction;
} Elevator;

Elevator elevators[NUM_ELEVATORS];

void initialize_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = 0;
        elevators[i].destination_floor = 0;
        elevators[i].direction = 0;
    }
}

void move_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        if (elevators[i].destination_floor!= elevators[i].current_floor) {
            if (elevators[i].destination_floor > elevators[i].current_floor) {
                elevators[i].current_floor++;
            } else {
                elevators[i].current_floor--;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    initialize_elevators();

    while (1) {
        system("clear");
        printf("Elevator Simulation\n");
        for (int i = 0; i < NUM_FLOORS; i++) {
            printf("%d ", i);
        }
        printf("\n");

        for (int i = 0; i < NUM_ELEVATORS; i++) {
            printf("Elevator %d: ", i + 1);
            if (elevators[i].destination_floor == 0) {
                printf("Idle\n");
            } else {
                printf("Moving to floor %d\n", elevators[i].destination_floor);
            }
        }

        int choice = rand() % NUM_ELEVATORS;
        int floor_choice = rand() % NUM_FLOORS;
        int direction_choice = rand() % 2;

        elevators[choice].destination_floor = floor_choice;
        elevators[choice].direction = direction_choice;

        move_elevators();

        usleep(ELEVATOR_SPEED * 1000000);
    }

    return 0;
}