//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3

typedef struct {
    int current_floor;
    int destination_floor;
    int moving_direction;
} Elevator;

Elevator elevators[NUM_ELEVATORS];

void initialize_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = rand() % NUM_FLOORS;
        elevators[i].destination_floor = rand() % NUM_FLOORS;
        elevators[i].moving_direction = rand() % 2 == 0? 1 : -1; // Randomly choose up or down
    }
}

void print_elevator_status() {
    printf("Elevator Status:\n");
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        printf("Elevator %d: Current floor %d, Destination floor %d, Moving direction %d\n",
               i + 1, elevators[i].current_floor, elevators[i].destination_floor, elevators[i].moving_direction);
    }
}

int main() {
    srand(time(NULL));
    initialize_elevators();
    print_elevator_status();

    while (1) {
        system("clear"); // Clear the console
        print_elevator_status();
        for (int i = 0; i < NUM_ELEVATORS; i++) {
            if (elevators[i].current_floor == elevators[i].destination_floor) {
                elevators[i].destination_floor = rand() % NUM_FLOORS;
            }
            elevators[i].current_floor += elevators[i].moving_direction;
            if (elevators[i].current_floor < 0) {
                elevators[i].current_floor = NUM_FLOORS - 1;
            } else if (elevators[i].current_floor >= NUM_FLOORS) {
                elevators[i].current_floor = 0;
            }
        }
        sleep(1);
    }

    return 0;
}