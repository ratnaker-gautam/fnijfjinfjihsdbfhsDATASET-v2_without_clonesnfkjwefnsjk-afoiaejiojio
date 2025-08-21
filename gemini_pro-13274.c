//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

#define MAX_FLOORS 10
#define MAX_ELEVATORS 4

typedef struct {
    int current_floor;
    int destination_floor;
    int direction; // 1 for up, -1 for down
    int passengers;
} Elevator;

typedef struct {
    int num_elevators;
    Elevator elevators[MAX_ELEVATORS];
} ElevatorSystem;

// Function to initialize the elevator system
void init_elevator_system(ElevatorSystem *system, int num_elevators) {
    system->num_elevators = num_elevators;
    for (int i = 0; i < num_elevators; i++) {
        system->elevators[i].current_floor = 0;
        system->elevators[i].destination_floor = 0;
        system->elevators[i].direction = 1;
        system->elevators[i].passengers = 0;
    }
}

// Function to print the state of the elevator system
void print_elevator_system(ElevatorSystem *system) {
    for (int i = 0; i < system->num_elevators; i++) {
        printf("Elevator %d: current floor %d, destination floor %d, direction %d, passengers %d\n",
            i + 1,
            system->elevators[i].current_floor,
            system->elevators[i].destination_floor,
            system->elevators[i].direction,
            system->elevators[i].passengers);
    }
}

// Function to update the state of the elevator system
void update_elevator_system(ElevatorSystem *system) {
    for (int i = 0; i < system->num_elevators; i++) {
        // Check if the elevator is at its destination floor
        if (system->elevators[i].current_floor == system->elevators[i].destination_floor) {
            // If so, unload the passengers
            system->elevators[i].passengers = 0;

            // If there are no more passengers waiting at this floor,
            // then the elevator can go idle
            if (system->elevators[i].direction == 1) {
                // Check if there are any passengers waiting at the next floor
                if (system->elevators[i].current_floor + 1 < MAX_FLOORS) {
                    for (int j = i + 1; j < system->num_elevators; j++) {
                        if (system->elevators[j].current_floor == system->elevators[i].current_floor + 1) {
                            system->elevators[i].destination_floor = system->elevators[j].current_floor;
                            system->elevators[i].direction = -1;
                            break;
                        }
                    }
                }
            } else if (system->elevators[i].direction == -1) {
                // Check if there are any passengers waiting at the previous floor
                if (system->elevators[i].current_floor - 1 >= 0) {
                    for (int j = i + 1; j < system->num_elevators; j++) {
                        if (system->elevators[j].current_floor == system->elevators[i].current_floor - 1) {
                            system->elevators[i].destination_floor = system->elevators[j].current_floor;
                            system->elevators[i].direction = 1;
                            break;
                        }
                    }
                }
            }

            // If there are no passengers waiting at the next or previous floor,
            // then the elevator can go idle
            if (system->elevators[i].destination_floor == system->elevators[i].current_floor) {
                system->elevators[i].direction = 0;
            }
        } else {
            // If the elevator is not at its destination floor,
            // then move it closer to its destination
            if (system->elevators[i].direction == 1) {
                system->elevators[i].current_floor++;
            } else if (system->elevators[i].direction == -1) {
                system->elevators[i].current_floor--;
            }
        }
    }
}

int main() {
    // Create an elevator system with 4 elevators
    ElevatorSystem system;
    init_elevator_system(&system, 4);

    // Print the initial state of the elevator system
    print_elevator_system(&system);

    // Update the state of the elevator system 10 times
    for (int i = 0; i < 10; i++) {
        update_elevator_system(&system);

        // Print the state of the elevator system after each update
        print_elevator_system(&system);
    }

    return 0;
}