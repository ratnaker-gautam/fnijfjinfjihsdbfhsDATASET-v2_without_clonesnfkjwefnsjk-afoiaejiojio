//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of floors and elevators
#define MAX_FLOORS 10
#define MAX_ELEVATORS 5

// Define the states of an elevator
#define IDLE 0
#define MOVING_UP 1
#define MOVING_DOWN 2

// Define the data structure for an elevator
typedef struct {
    int id;
    int state;
    int current_floor;
    int destination_floor;
} Elevator;

// Define the data structure for the elevator system
typedef struct {
    Elevator elevators[MAX_ELEVATORS];
    int num_floors;
    int num_elevators;
} ElevatorSystem;

// Initialize the elevator system
void init_elevator_system(ElevatorSystem *system, int num_floors, int num_elevators) {
    system->num_floors = num_floors;
    system->num_elevators = num_elevators;

    for (int i = 0; i < num_elevators; i++) {
        system->elevators[i].id = i;
        system->elevators[i].state = IDLE;
        system->elevators[i].current_floor = 0;
        system->elevators[i].destination_floor = -1;
    }
}

// Request an elevator to go to a specific floor. Returns true if a elevator is available false otherwise
int request_elevator(ElevatorSystem *system, int floor)
{
    // Find an idle elevator
    for (int i = 0; i < system->num_elevators; i++) {
        if (system->elevators[i].state == IDLE) {
            // Set the elevator's destination floor
            system->elevators[i].destination_floor = floor;
            // Set the elevator's state to moving up
            system->elevators[i].state = MOVING_UP;
            // Return true to indicate that an elevator is available
            return 1;
        }
    }
    // Return false to indicate that no elevator is available
    return 0;
}

// Update the state of the elevator system
void update_elevator_system(ElevatorSystem *system) {
    for (int i = 0; i < system->num_elevators; i++) {
        Elevator *elevator = &system->elevators[i];

        // If the elevator is idle, do nothing
        if (elevator->state == IDLE) {
            continue;
        }

        // If the elevator is moving up, and it has reached its destination floor, set its state to idle and clear its destination floor
        if (elevator->state == MOVING_UP && elevator->current_floor == elevator->destination_floor) {
            elevator->state = IDLE;
            elevator->destination_floor = -1;
        }

        // If the elevator is moving down, and it has reached its destination floor, set its state to idle and clear its destination floor
        if (elevator->state == MOVING_DOWN && elevator->current_floor == elevator->destination_floor) {
            elevator->state = IDLE;
            elevator->destination_floor = -1;
        }

        // If the elevator is moving up, and it has not reached its destination floor, move it up one floor
        if (elevator->state == MOVING_UP) {
            elevator->current_floor++;
        }

        // If the elevator is moving down, and it has not reached its destination floor, move it down one floor
        if (elevator->state == MOVING_DOWN) {
            elevator->current_floor--;
        }
    }
}

// Print the state of the elevator system
void print_elevator_system(ElevatorSystem *system) {
    printf("Elevator System State:\n");
    for (int i = 0; i < system->num_elevators; i++) {
        Elevator *elevator = &system->elevators[i];
        printf("Elevator %d: state = %d, current floor = %d, destination floor = %d\n", elevator->id, elevator->state, elevator->current_floor, elevator->destination_floor);
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create an elevator system with 10 floors and 5 elevators
    ElevatorSystem system;
    init_elevator_system(&system, 10, 5);

    // Print the initial state of the elevator system
    print_elevator_system(&system);

    // Request an elevator to go to the 5th floor
    request_elevator(&system, 5);

    // Update the state of the elevator system
    update_elevator_system(&system);

    // Print the updated state of the elevator system
    print_elevator_system(&system);

    return 0;
}