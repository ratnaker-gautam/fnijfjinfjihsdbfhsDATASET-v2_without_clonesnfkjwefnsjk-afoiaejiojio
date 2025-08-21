//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Elevator states
enum elevator_state {
    IDLE,
    MOVING,
    DOOR_OPEN
};

// Elevator directions
enum elevator_direction {
    UP,
    DOWN
};

// Elevator struct
struct elevator {
    int current_floor;
    int next_floor;
    enum elevator_state state;
    enum elevator_direction direction;
};

// Initialize the elevator
void elevator_init(struct elevator *elevator) {
    elevator->current_floor = 0;
    elevator->next_floor = 0;
    elevator->state = IDLE;
    elevator->direction = UP;
}

// Request the elevator to go to a floor
void elevator_request(struct elevator *elevator, int floor) {
    if (elevator->state == IDLE) {
        elevator->next_floor = floor;
        elevator->state = MOVING;
        elevator->direction = floor > elevator->current_floor ? UP : DOWN;
    } else {
        // Elevator is busy, add the request to the queue
        printf("Elevator is busy, request added to queue.\n");
    }
}

// Simulate the elevator moving one floor
void elevator_tick(struct elevator *elevator) {
    if (elevator->state == MOVING) {
        if (elevator->current_floor == elevator->next_floor) {
            elevator->state = DOOR_OPEN;
            printf("Elevator has arrived at floor %d\n", elevator->current_floor);
        } else {
            elevator->current_floor += elevator->direction;
            printf("Elevator is moving to floor %d\n", elevator->current_floor);
        }
    } else if (elevator->state == DOOR_OPEN) {
        // Simulate passengers getting on and off the elevator
        printf("Passengers are getting on and off the elevator\n");
        sleep(1);
        elevator->state = IDLE;
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create an elevator
    struct elevator elevator;
    elevator_init(&elevator);

    // Simulate the elevator for 100 time steps
    for (int i = 0; i < 100; i++) {
        // Generate a random floor request
        int floor = rand() % 10;

        // Request the elevator to go to the floor
        elevator_request(&elevator, floor);

        // Simulate the elevator moving one floor
        elevator_tick(&elevator);
    }

    return 0;
}