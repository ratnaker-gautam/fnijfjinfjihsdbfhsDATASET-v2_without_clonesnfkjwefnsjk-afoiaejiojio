//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: future-proof
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of floors and elevators in the simulation.
#define MAX_FLOORS 10
#define MAX_ELEVATORS 4

// Define the states of an elevator.
enum elevator_state {
    IDLE,
    MOVING_UP,
    MOVING_DOWN,
    ARRIVED
};

// Define the data structure for an elevator.
struct elevator {
    int8_t current_floor;
    int8_t destination_floor;
    enum elevator_state state;
};

// Create an array of elevators.
struct elevator elevators[MAX_ELEVATORS];

// Create a queue of passengers waiting for an elevator.
struct queue {
    int8_t head;
    int8_t tail;
    int8_t size;
    int8_t data[MAX_FLOORS];
};

// Create a queue for each floor.
struct queue queues[MAX_FLOORS];

// Initialize the elevators and queues.
void initialize() {
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        elevators[i].current_floor = 0;
        elevators[i].destination_floor = -1;
        elevators[i].state = IDLE;
    }

    for (int i = 0; i < MAX_FLOORS; i++) {
        queues[i].head = 0;
        queues[i].tail = 0;
        queues[i].size = 0;
    }
}

// Add a passenger to the queue for the specified floor.
void add_passenger(int8_t floor) {
    if (queues[floor].size < MAX_FLOORS) {
        queues[floor].data[queues[floor].tail++] = floor;
        queues[floor].size++;
    }
}

// Get the next passenger from the queue for the specified floor.
int8_t get_next_passenger(int8_t floor) {
    if (queues[floor].size > 0) {
        return queues[floor].data[queues[floor].head++];
    } else {
        return -1;
    }
}

// Move an elevator to the next floor.
void move_elevator(struct elevator *elevator) {
    if (elevator->state == MOVING_UP) {
        elevator->current_floor++;
    } else if (elevator->state == MOVING_DOWN) {
        elevator->current_floor--;
    }

    if (elevator->current_floor == elevator->destination_floor) {
        elevator->state = ARRIVED;
    }
}

// Update the state of all elevators.
void update_elevators() {
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        switch (elevators[i].state) {
            case IDLE:
                // Check if there are any passengers waiting for an elevator.
                for (int j = 0; j < MAX_FLOORS; j++) {
                    if (queues[j].size > 0) {
                        // Assign the elevator to the first passenger in the queue.
                        elevators[i].destination_floor = get_next_passenger(j);
                        elevators[i].state = MOVING_UP;
                        break;
                    }
                }
                break;
            case MOVING_UP:
                // Check if the elevator has reached its destination floor.
                if (elevators[i].current_floor == elevators[i].destination_floor) {
                    elevators[i].state = ARRIVED;
                } else {
                    // Move the elevator up one floor.
                    move_elevator(&elevators[i]);
                }
                break;
            case MOVING_DOWN:
                // Check if the elevator has reached its destination floor.
                if (elevators[i].current_floor == elevators[i].destination_floor) {
                    elevators[i].state = ARRIVED;
                } else {
                    // Move the elevator down one floor.
                    move_elevator(&elevators[i]);
                }
                break;
            case ARRIVED:
                // Open the elevator doors and let the passengers off.
                // ...

                // Reset the elevator's destination floor and state.
                elevators[i].destination_floor = -1;
                elevators[i].state = IDLE;
                break;
        }
    }
}

// Print the current state of the elevators and queues.
void print_state() {
    printf("Elevators:\n");
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        printf("Elevator %d: ", i);
        switch (elevators[i].state) {
            case IDLE:
                printf("IDLE");
                break;
            case MOVING_UP:
                printf("MOVING UP");
                break;
            case MOVING_DOWN:
                printf("MOVING DOWN");
                break;
            case ARRIVED:
                printf("ARRIVED");
                break;
        }
        printf(" at floor %d\n", elevators[i].current_floor);
    }

    printf("Queues:\n");
    for (int i = 0; i < MAX_FLOORS; i++) {
        printf("Floor %d: ", i);
        if (queues[i].size > 0) {
            for (int j = queues[i].head; j < queues[i].tail; j++) {
                printf("%d ", queues[i].data[j]);
            }
        } else {
            printf("EMPTY");
        }
        printf("\n");
    }
}

// Main function.
int main() {
    // Initialize the elevators and queues.
    initialize();

    // Add some passengers to the queues.
    add_passenger(0);
    add_passenger(2);
    add_passenger(4);
    add_passenger(6);
    add_passenger(8);

    // Update the state of the elevators.
    update_elevators();

    // Print the current state of the elevators and queues.
    print_state();

    return 0;
}