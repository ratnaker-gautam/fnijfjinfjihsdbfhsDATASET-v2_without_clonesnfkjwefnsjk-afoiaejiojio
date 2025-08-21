//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the maximum number of floors and elevators in the building
#define MAX_FLOORS 10
#define MAX_ELEVATORS 4

// Define the elevator states
enum elevator_state {
    IDLE,
    UP,
    DOWN
};

// Define the elevator direction
enum elevator_direction {
    UPWARD,
    DOWNWARD
};

// Define the elevator struct
typedef struct elevator {
    int current_floor;
    int destination_floor;
    enum elevator_state state;
    enum elevator_direction direction;
} Elevator;

// Create an array of elevators
Elevator elevators[MAX_ELEVATORS];

// Initialize the elevators
void initialize_elevators() {
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        elevators[i].current_floor = 1;
        elevators[i].destination_floor = 1;
        elevators[i].state = IDLE;
        elevators[i].direction = UPWARD;
    }
}

// Move the elevators
void move_elevators() {
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        Elevator *elevator = &elevators[i];

        // If the elevator is idle, check if there are any requests
        if (elevator->state == IDLE) {
            // Get the next request
            int request_floor = get_next_request();

            // If there is a request, set the elevator's destination floor and state
            if (request_floor != -1) {
                elevator->destination_floor = request_floor;
                elevator->state = UP;

                // Set the elevator's direction based on the request floor
                if (request_floor > elevator->current_floor) {
                    elevator->direction = UPWARD;
                } else {
                    elevator->direction = DOWNWARD;
                }
            }
        }

        // If the elevator is moving, update its current floor
        else if (elevator->state == UP || elevator->state == DOWN) {
            if (elevator->direction == UPWARD) {
                elevator->current_floor++;
            } else {
                elevator->current_floor--;
            }

            // If the elevator has reached its destination floor, set its state to idle
            if (elevator->current_floor == elevator->destination_floor) {
                elevator->state = IDLE;
            }
        }
    }
}

// Get the next request
int get_next_request() {
    // Simulate getting the next request from a queue

    // Return -1 if there are no requests
    return -1;
}

// Print the elevator status
void print_elevator_status() {
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        Elevator *elevator = &elevators[i];

        printf("Elevator %d: ", i + 1);

        switch (elevator->state) {
            case IDLE:
                printf("Idle");
                break;
            case UP:
                printf("Moving up");
                break;
            case DOWN:
                printf("Moving down");
                break;
        }

        printf(" (Floor %d)\n", elevator->current_floor);
    }
}

// Main function
int main() {
    // Initialize the elevators
    initialize_elevators();

    // Move the elevators
    move_elevators();

    // Print the elevator status
    print_elevator_status();

    return 0;
}