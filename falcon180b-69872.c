//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define MAX_PASSENGERS 10

typedef struct {
    int floor;
    int direction;
    int passengers;
} Elevator;

int main() {
    Elevator elevators[NUM_ELEVATORS];
    int passengers[NUM_ELEVATORS];
    int current_floor[NUM_ELEVATORS];
    int num_passengers;
    int elevator_index;
    int floor_index;
    int i;

    // Initialize elevators
    for (i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].floor = 1;
        elevators[i].direction = 1;
        elevators[i].passengers = 0;
        passengers[i] = 0;
        current_floor[i] = 1;
    }

    // Randomly generate number of passengers
    srand(time(NULL));
    num_passengers = rand() % MAX_PASSENGERS + 1;

    // Distribute passengers among elevators
    for (i = 0; i < num_passengers; i++) {
        elevator_index = rand() % NUM_ELEVATORS;
        passengers[elevator_index]++;
    }

    // Main loop
    while (1) {
        printf("Current floor: %d\n", current_floor[0]);
        printf("Number of passengers: %d\n", passengers[0]);
        printf("Press enter to call elevator...\n");
        getchar();
        elevator_index = rand() % NUM_ELEVATORS;
        if (passengers[elevator_index] == 0) {
            printf("Elevator %d is empty.\n", elevator_index + 1);
        } else {
            printf("Elevator %d has %d passengers.\n", elevator_index + 1, passengers[elevator_index]);
        }
        printf("Press enter to continue...\n");
        getchar();
    }

    return 0;
}