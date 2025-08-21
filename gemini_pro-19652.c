//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of floors and elevators
#define MAX_FLOORS 10
#define MAX_ELEVATORS 4

// Define the states of an elevator
#define IDLE 0
#define UP 1
#define DOWN 2

// Define the data structure for an elevator
typedef struct {
    int id;
    int current_floor;
    int destination_floor;
    int state;
} elevator;

// Define the data structure for the elevator system
typedef struct {
    elevator elevators[MAX_ELEVATORS];
    int num_floors;
    int num_elevators;
} elevator_system;

// Initialize the elevator system
void initialize_elevator_system(elevator_system *system, int num_floors, int num_elevators) {
    system->num_floors = num_floors;
    system->num_elevators = num_elevators;
    for (int i = 0; i < num_elevators; i++) {
        system->elevators[i].id = i;
        system->elevators[i].current_floor = 0;
        system->elevators[i].destination_floor = -1;
        system->elevators[i].state = IDLE;
    }
}

// Request an elevator to go to a certain floor
void request_elevator(elevator_system *system, int floor) {
    // Find an idle elevator
    for (int i = 0; i < system->num_elevators; i++) {
        if (system->elevators[i].state == IDLE) {
            system->elevators[i].destination_floor = floor;
            system->elevators[i].state = UP;
            break;
        }
    }
}

// Update the state of the elevators
void update_elevators(elevator_system *system) {
    for (int i = 0; i < system->num_elevators; i++) {
        elevator *e = &system->elevators[i];
        switch (e->state) {
            case IDLE:
                // Do nothing
                break;
            case UP:
                // Move up one floor
                e->current_floor++;
                if (e->current_floor == e->destination_floor) {
                    e->state = IDLE;
                }
                break;
            case DOWN:
                // Move down one floor
                e->current_floor--;
                if (e->current_floor == e->destination_floor) {
                    e->state = IDLE;
                }
                break;
        }
    }
}

// Print the state of the elevator system
void print_elevator_system(elevator_system *system) {
    printf("Elevator system:\n");
    for (int i = 0; i < system->num_elevators; i++) {
        elevator *e = &system->elevators[i];
        printf("Elevator %d: current floor = %d, destination floor = %d, state = %s\n", e->id, e->current_floor, e->destination_floor, e->state == IDLE ? "IDLE" : e->state == UP ? "UP" : "DOWN");
    }
}

// Main function
int main() {
    // Initialize the elevator system
    elevator_system system;
    initialize_elevator_system(&system, MAX_FLOORS, MAX_ELEVATORS);

    // Request an elevator to go to the 5th floor
    request_elevator(&system, 5);

    // Update the state of the elevators
    update_elevators(&system);

    // Print the state of the elevator system
    print_elevator_system(&system);

    return 0;
}