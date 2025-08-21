//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Elevator states
#define IDLE 0
#define UP 1
#define DOWN 2
#define DOOR_OPEN 3

// Floor states
#define REQUESTED_UP 1
#define REQUESTED_DOWN 2

// Number of floors and elevators
#define NUM_FLOORS 10
#define NUM_ELEVATORS 3

// Elevator data structure
typedef struct {
    int state;
    int current_floor;
    int destination_floor;
    int requested_floors[NUM_FLOORS];
} Elevator;

// Floor data structure
typedef struct {
    int requested_up;
    int requested_down;
} Floor;

// Elevator array
Elevator elevators[NUM_ELEVATORS];

// Floor array
Floor floors[NUM_FLOORS];

// Initialize the elevator simulation
void initialize() {
    // Initialize elevators
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].state = IDLE;
        elevators[i].current_floor = 0;
        elevators[i].destination_floor = -1;
        for (int j = 0; j < NUM_FLOORS; j++) {
            elevators[i].requested_floors[j] = 0;
        }
    }

    // Initialize floors
    for (int i = 0; i < NUM_FLOORS; i++) {
        floors[i].requested_up = 0;
        floors[i].requested_down = 0;
    }
}

// Request an elevator to go to a floor
void request_elevator(int floor, int direction) {
    if (direction == REQUESTED_UP) {
        floors[floor].requested_up = 1;
    } else if (direction == REQUESTED_DOWN) {
        floors[floor].requested_down = 1;
    }
}

// Update the elevator simulation
void update() {
    // Update elevators
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        // If the elevator is idle, find a floor to go to
        if (elevators[i].state == IDLE) {
            for (int j = 0; j < NUM_FLOORS; j++) {
                if (floors[j].requested_up || floors[j].requested_down) {
                    elevators[i].destination_floor = j;
                    if (floors[j].requested_up) {
                        elevators[i].state = UP;
                    } else if (floors[j].requested_down) {
                        elevators[i].state = DOWN;
                    }
                    break;
                }
            }
        }

        // If the elevator is moving, move it towards its destination
        else if (elevators[i].state == UP || elevators[i].state == DOWN) {
            if (elevators[i].current_floor == elevators[i].destination_floor) {
                elevators[i].state = DOOR_OPEN;
            } else if (elevators[i].state == UP) {
                elevators[i].current_floor++;
            } else if (elevators[i].state == DOWN) {
                elevators[i].current_floor--;
            }
        }

        // If the elevator is at a floor with a request, stop and open the door
        else if (elevators[i].state == DOOR_OPEN) {
            if (floors[elevators[i].current_floor].requested_up || floors[elevators[i].current_floor].requested_down) {
                elevators[i].state = IDLE;
                floors[elevators[i].current_floor].requested_up = 0;
                floors[elevators[i].current_floor].requested_down = 0;
            }
        }
    }
}

// Print the elevator simulation
void print() {
    // Print elevator states
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        printf("Elevator %d: ", i);
        if (elevators[i].state == IDLE) {
            printf("Idle");
        } else if (elevators[i].state == UP) {
            printf("Going up");
        } else if (elevators[i].state == DOWN) {
            printf("Going down");
        } else if (elevators[i].state == DOOR_OPEN) {
            printf("Door open");
        }
        printf(" at floor %d\n", elevators[i].current_floor);
    }

    // Print floor requests
    for (int i = 0; i < NUM_FLOORS; i++) {
        printf("Floor %d: ", i);
        if (floors[i].requested_up) {
            printf("Up requested");
        }
        if (floors[i].requested_down) {
            printf("Down requested");
        }
        if (!floors[i].requested_up && !floors[i].requested_down) {
            printf("No requests");
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Initialize the elevator simulation
    initialize();

    // Request an elevator to go to the 5th floor
    request_elevator(5, REQUESTED_UP);

    // Request an elevator to go to the 3rd floor
    request_elevator(3, REQUESTED_DOWN);

    // Update the elevator simulation
    update();

    // Print the elevator simulation
    print();

    return 0;
}