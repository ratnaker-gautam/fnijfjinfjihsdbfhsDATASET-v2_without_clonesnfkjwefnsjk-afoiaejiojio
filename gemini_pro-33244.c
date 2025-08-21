//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: inquisitive
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdbool.h>

// Elevator states
#define ELEVATOR_IDLE 0
#define ELEVATOR_MOVING_UP 1
#define ELEVATOR_MOVING_DOWN 2
#define ELEVATOR_DOORS_OPEN 3

// Elevator directions
#define ELEVATOR_UP 1
#define ELEVATOR_DOWN -1

// Maximum number of floors and elevators
#define MAX_FLOORS 10
#define MAX_ELEVATORS 5

// Elevator structure
typedef struct {
    int id;
    int state;
    int direction;
    int current_floor;
    int destination_floor;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} elevator_t;

// Elevator array
static elevator_t elevators[MAX_ELEVATORS];

// Floor request queue
static int floor_requests[MAX_FLOORS];

// Initialize the elevator simulation
void elevator_init() {
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        elevators[i].id = i;
        elevators[i].state = ELEVATOR_IDLE;
        elevators[i].direction = ELEVATOR_UP;
        elevators[i].current_floor = 0;
        elevators[i].destination_floor = -1;
        pthread_mutex_init(&elevators[i].mutex, NULL);
        pthread_cond_init(&elevators[i].cond, NULL);
    }

    for (int i = 0; i < MAX_FLOORS; i++) {
        floor_requests[i] = 0;
    }
}

// Request an elevator to go to a specific floor
void request_elevator(int floor) {
    floor_requests[floor] = 1;
}

// Move an elevator to the next floor
void move_elevator(elevator_t *elevator) {
    if (elevator->state == ELEVATOR_IDLE) {
        // Find the closest floor with a request
        int closest_floor = -1;
        int min_distance = MAX_FLOORS;
        for (int i = 0; i < MAX_FLOORS; i++) {
            if (floor_requests[i] && abs(i - elevator->current_floor) < min_distance) {
                closest_floor = i;
                min_distance = abs(i - elevator->current_floor);
            }
        }

        // If there is a request, set the elevator's destination floor and direction
        if (closest_floor != -1) {
            elevator->destination_floor = closest_floor;
            elevator->direction = elevator->current_floor < closest_floor ? ELEVATOR_UP : ELEVATOR_DOWN;
            elevator->state = ELEVATOR_MOVING_UP;
        }
    } else if (elevator->state == ELEVATOR_MOVING_UP || elevator->state == ELEVATOR_MOVING_DOWN) {
        // Move the elevator one floor in the current direction
        elevator->current_floor += elevator->direction;

        // If the elevator has reached its destination floor, open the doors
        if (elevator->current_floor == elevator->destination_floor) {
            elevator->state = ELEVATOR_DOORS_OPEN;
            pthread_cond_broadcast(&elevator->cond);
        }
    } else if (elevator->state == ELEVATOR_DOORS_OPEN) {
        // Close the doors and move the elevator to the next floor
        elevator->state = elevator->direction == ELEVATOR_UP ? ELEVATOR_MOVING_UP : ELEVATOR_MOVING_DOWN;
        elevator->destination_floor = elevator->direction == ELEVATOR_UP ? elevator->current_floor + 1 : elevator->current_floor - 1;
    }
}

// Wait for an elevator to arrive at a specific floor
void wait_for_elevator(int floor) {
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        pthread_mutex_lock(&elevators[i].mutex);
        while (elevators[i].state != ELEVATOR_DOORS_OPEN || elevators[i].current_floor != floor) {
            pthread_cond_wait(&elevators[i].cond, &elevators[i].mutex);
        }
        pthread_mutex_unlock(&elevators[i].mutex);
    }
}

// Enter an elevator
void enter_elevator(int floor) {
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        pthread_mutex_lock(&elevators[i].mutex);
        if (elevators[i].state == ELEVATOR_DOORS_OPEN && elevators[i].current_floor == floor) {
            // Enter the elevator and set the destination floor
            printf("Entered elevator %d on floor %d\n", elevators[i].id, elevators[i].current_floor);
            elevators[i].destination_floor = -1;
            pthread_cond_signal(&elevators[i].cond);
            pthread_mutex_unlock(&elevators[i].mutex);
            return;
        }
        pthread_mutex_unlock(&elevators[i].mutex);
    }
}

// Exit an elevator
void exit_elevator(int floor) {
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        pthread_mutex_lock(&elevators[i].mutex);
        if (elevators[i].state == ELEVATOR_DOORS_OPEN && elevators[i].current_floor == floor) {
            // Exit the elevator
            printf("Exited elevator %d on floor %d\n", elevators[i].id, elevators[i].current_floor);
            pthread_cond_signal(&elevators[i].cond);
            pthread_mutex_unlock(&elevators[i].mutex);
            return;
        }
        pthread_mutex_unlock(&elevators[i].mutex);
    }
}

// Elevator simulation thread
void *elevator_thread(void *arg) {
    elevator_t *elevator = (elevator_t *)arg;

    while (true) {
        pthread_mutex_lock(&elevator->mutex);
        move_elevator(elevator);
        pthread_mutex_unlock(&elevator->mutex);
    }

    return NULL;
}

// Main function
int main() {
    // Initialize the elevator simulation
    elevator_init();

    // Create elevator threads
    pthread_t elevator_threads[MAX_ELEVATORS];
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        pthread_create(&elevator_threads[i], NULL, elevator_thread, &elevators[i]);
    }

    // Request an elevator to go to the 5th floor
    request_elevator(5);

    // Wait for the elevator to arrive at the 5th floor
    wait_for_elevator(5);

    // Enter the elevator
    enter_elevator(5);

    // Set the destination floor to the 10th floor
    elevators[0].destination_floor = 10;

    // Wait for the elevator to arrive at the 10th floor
    wait_for_elevator(10);

    // Exit the elevator
    exit_elevator(10);

    return 0;
}