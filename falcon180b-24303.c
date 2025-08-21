//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3

// Elevator structure
typedef struct {
    int current_floor;
    int destination_floor;
    int direction;
} elevator_t;

// Initialize elevator array
void init_elevators(elevator_t elevators[]) {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = rand() % NUM_FLOORS;
        elevators[i].destination_floor = rand() % NUM_FLOORS;
        elevators[i].direction = rand() % 2 == 0? 1 : -1; // Randomize direction (up or down)
    }
}

// Move an elevator to its destination floor
void move_elevator(elevator_t* elevator) {
    if (elevator->current_floor == elevator->destination_floor) {
        return;
    }

    if (elevator->destination_floor > elevator->current_floor) {
        elevator->current_floor++;
    } else {
        elevator->current_floor--;
    }
}

// Update all elevators
void update_elevators(elevator_t elevators[]) {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        move_elevator(&elevators[i]);
    }
}

// Print elevator status
void print_elevator_status(elevator_t elevator) {
    printf("Elevator %d: Current floor: %d, Destination floor: %d, Direction: %d\n",
           elevator.current_floor, elevator.destination_floor, elevator.direction);
}

// Print all elevator statuses
void print_elevator_statuses(elevator_t elevators[]) {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        print_elevator_status(elevators[i]);
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator with current time

    elevator_t elevators[NUM_ELEVATORS];
    init_elevators(elevators);

    while (1) {
        system("clear"); // Clear console
        print_elevator_statuses(elevators);
        update_elevators(elevators);
        usleep(100000); // Sleep for 100 milliseconds
    }

    return 0;
}