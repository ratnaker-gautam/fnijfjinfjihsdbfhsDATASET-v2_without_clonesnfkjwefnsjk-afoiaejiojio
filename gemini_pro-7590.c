//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of floors and elevators
#define MAX_FLOORS 10
#define MAX_ELEVATORS 4

// Define the elevator states
#define ELEVATOR_STATE_IDLE 0
#define ELEVATOR_STATE_MOVING 1
#define ELEVATOR_STATE_DOOR_OPEN 2

// Define the elevator directions
#define ELEVATOR_DIRECTION_UP 1
#define ELEVATOR_DIRECTION_DOWN -1

// Define the passenger states
#define PASSENGER_STATE_WAITING 0
#define PASSENGER_STATE_IN_ELEVATOR 1
#define PASSENGER_STATE_EXITED 2

// Define the elevator structure
typedef struct {
    int id;
    int state;
    int direction;
    int current_floor;
    int destination_floor;
    int passengers[MAX_FLOORS];
} elevator_t;

// Define the passenger structure
typedef struct {
    int id;
    int start_floor;
    int destination_floor;
    int state;
} passenger_t;

// Create an array of elevators
elevator_t elevators[MAX_ELEVATORS];

// Create an array of passengers
passenger_t passengers[MAX_FLOORS * MAX_ELEVATORS];

// Initialize the elevator system
void init_elevator_system() {
    // Initialize the elevators
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        elevators[i].id = i;
        elevators[i].state = ELEVATOR_STATE_IDLE;
        elevators[i].direction = ELEVATOR_DIRECTION_UP;
        elevators[i].current_floor = 1;
        elevators[i].destination_floor = 1;
        for (int j = 0; j < MAX_FLOORS; j++) {
            elevators[i].passengers[j] = 0;
        }
    }

    // Initialize the passengers
    for (int i = 0; i < MAX_FLOORS * MAX_ELEVATORS; i++) {
        passengers[i].id = i;
        passengers[i].start_floor = rand() % MAX_FLOORS + 1;
        passengers[i].destination_floor = rand() % MAX_FLOORS + 1;
        passengers[i].state = PASSENGER_STATE_WAITING;
    }
}

// Update the elevator system
void update_elevator_system() {
    // Update the elevators
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        elevator_t *elevator = &elevators[i];

        // If the elevator is idle, check if there are any passengers waiting
        if (elevator->state == ELEVATOR_STATE_IDLE) {
            for (int j = 0; j < MAX_FLOORS; j++) {
                if (passengers[j].state == PASSENGER_STATE_WAITING && passengers[j].start_floor == elevator->current_floor) {
                    // Add the passenger to the elevator
                    elevator->passengers[j] = 1;
                    passengers[j].state = PASSENGER_STATE_IN_ELEVATOR;

                    // Set the elevator's destination floor
                    if (passengers[j].destination_floor > elevator->destination_floor) {
                        elevator->destination_floor = passengers[j].destination_floor;
                    }
                }
            }

            // If the elevator has no passengers, set its state to idle
            if (elevator->passengers[0] == 0) {
                elevator->state = ELEVATOR_STATE_IDLE;
            } else {
                // Set the elevator's direction
                if (elevator->destination_floor > elevator->current_floor) {
                    elevator->direction = ELEVATOR_DIRECTION_UP;
                } else {
                    elevator->direction = ELEVATOR_DIRECTION_DOWN;
                }

                // Set the elevator's state to moving
                elevator->state = ELEVATOR_STATE_MOVING;
            }
        }

        // If the elevator is moving, move it to the next floor
        if (elevator->state == ELEVATOR_STATE_MOVING) {
            if (elevator->direction == ELEVATOR_DIRECTION_UP) {
                elevator->current_floor++;
            } else {
                elevator->current_floor--;
            }

            // Check if the elevator has reached its destination floor
            if (elevator->current_floor == elevator->destination_floor) {
                // Open the elevator doors
                elevator->state = ELEVATOR_STATE_DOOR_OPEN;

                // Let the passengers exit the elevator
                for (int j = 0; j < MAX_FLOORS; j++) {
                    if (elevator->passengers[j] == 1 && passengers[j].destination_floor == elevator->current_floor) {
                        elevator->passengers[j] = 0;
                        passengers[j].state = PASSENGER_STATE_EXITED;
                    }
                }

                // Close the elevator doors
                elevator->state = ELEVATOR_STATE_IDLE;
            }
        }
    }
}

// Print the elevator system
void print_elevator_system() {
    // Print the elevators
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        elevator_t *elevator = &elevators[i];
        printf("Elevator %d: state=%d, direction=%d, current_floor=%d, destination_floor=%d, passengers=[", elevator->id, elevator->state, elevator->direction, elevator->current_floor, elevator->destination_floor);
        for (int j = 0; j < MAX_FLOORS; j++) {
            printf("%d", elevator->passengers[j]);
            if (j < MAX_FLOORS - 1) {
                printf(", ");
            }
        }
        printf("]\n");
    }

    // Print the passengers
    for (int i = 0; i < MAX_FLOORS * MAX_ELEVATORS; i++) {
        passenger_t *passenger = &passengers[i];
        printf("Passenger %d: start_floor=%d, destination_floor=%d, state=%d\n", passenger->id, passenger->start_floor, passenger->destination_floor, passenger->state);
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the elevator system
    init_elevator_system();

    // Update the elevator system
    for (int i = 0; i < 100; i++) {
        update_elevator_system();
    }

    // Print the elevator system
    print_elevator_system();

    return 0;
}