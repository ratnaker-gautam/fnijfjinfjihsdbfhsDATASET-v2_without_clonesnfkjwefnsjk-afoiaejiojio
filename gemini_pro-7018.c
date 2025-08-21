//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: ephemeral
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>

// Elevator state
typedef enum {
    IDLE,
    UP,
    DOWN
} State;

// Shared data
typedef struct {
    int current_floor;
    int destination_floor;
    State state;
    pthread_mutex_t lock;
    pthread_cond_t cond;
} Elevator;

// Initialize the elevator
void init_elevator(Elevator *elevator) {
    elevator->current_floor = 1;
    elevator->destination_floor = 1;
    elevator->state = IDLE;
    pthread_mutex_init(&elevator->lock, NULL);
    pthread_cond_init(&elevator->cond, NULL);
}

// Request the elevator to go to a floor
void request_elevator(Elevator *elevator, int floor) {
    pthread_mutex_lock(&elevator->lock);

    // Wait until the elevator is idle
    while (elevator->state != IDLE) {
        pthread_cond_wait(&elevator->cond, &elevator->lock);
    }

    // Set the destination floor
    elevator->destination_floor = floor;

    // Start the elevator moving
    elevator->state = UP;

    pthread_mutex_unlock(&elevator->lock);

    // Signal the elevator that it can start moving
    pthread_cond_signal(&elevator->cond);
}

// Move the elevator to the next floor
void move_elevator(Elevator *elevator) {
    pthread_mutex_lock(&elevator->lock);

    // Check if the elevator is at the destination floor
    if (elevator->current_floor == elevator->destination_floor) {
        // Stop the elevator
        elevator->state = IDLE;

        // Signal the elevator that it can stop moving
        pthread_cond_signal(&elevator->cond);
    } else {
        // Move the elevator to the next floor
        if (elevator->current_floor < elevator->destination_floor) {
            elevator->current_floor++;
        } else {
            elevator->current_floor--;
        }
    }

    pthread_mutex_unlock(&elevator->lock);
}

// Main function
int main() {
    // Initialize the elevator
    Elevator elevator;
    init_elevator(&elevator);

    // Request the elevator to go to the 5th floor
    request_elevator(&elevator, 5);

    // Move the elevator to the next floor
    move_elevator(&elevator);

    // Wait for the elevator to reach the 5th floor
    pthread_mutex_lock(&elevator.lock);
    while (elevator.current_floor != 5) {
        pthread_cond_wait(&elevator.cond, &elevator.lock);
    }
    pthread_mutex_unlock(&elevator.lock);

    // Print that the elevator has reached the 5th floor
    printf("The elevator has reached the 5th floor.\n");

    return 0;
}