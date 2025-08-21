//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

// Number of floors
#define NUM_FLOORS 10

// Number of elevators
#define NUM_ELEVATORS 2

// Maximum number of people in an elevator
#define MAX_PASSENGERS 4

// Elevator states
typedef enum {
    ELEVATOR_IDLE,
    ELEVATOR_MOVING_UP,
    ELEVATOR_MOVING_DOWN
} elevator_state_t;

// Elevator structure
typedef struct {
    int floor;
    elevator_state_t state;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
    sem_t sem;
} elevator_t;

// Passenger structure
typedef struct {
    int floor;
    int destination;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} passenger_t;

// Elevator array
elevator_t elevators[NUM_ELEVATORS];

// Passenger array
passenger_t passengers[MAX_PASSENGERS];

// Semaphore to protect the elevators array
sem_t elevators_sem;

// Mutex to protect the passengers array
pthread_mutex_t passengers_mutex;

// Initialize the elevators
void init_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].floor = 0;
        elevators[i].state = ELEVATOR_IDLE;
        pthread_mutex_init(&elevators[i].mutex, NULL);
        pthread_cond_init(&elevators[i].cond, NULL);
        sem_init(&elevators[i].sem, 0, 0);
    }
}

// Initialize the passengers
void init_passengers() {
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        passengers[i].floor = rand() % NUM_FLOORS;
        passengers[i].destination = rand() % NUM_FLOORS;
        pthread_mutex_init(&passengers[i].mutex, NULL);
        pthread_cond_init(&passengers[i].cond, NULL);
    }
}

// Elevator thread function
void *elevator_thread(void *arg) {
    elevator_t *elevator = (elevator_t *)arg;

    while (1) {
        // Wait for a passenger to enter the elevator
        sem_wait(&elevator->sem);

        // Lock the elevator mutex
        pthread_mutex_lock(&elevator->mutex);

        // Check if the elevator is full
        if (elevator->state == ELEVATOR_IDLE) {
            // Set the elevator state to moving
            elevator->state = ELEVATOR_MOVING_UP;
        }

        // Unlock the elevator mutex
        pthread_mutex_unlock(&elevator->mutex);

        // Move the elevator to the passenger's floor
        while (elevator->floor != passengers[elevator->floor].floor) {
            if (elevator->floor < passengers[elevator->floor].floor) {
                elevator->floor++;
            } else {
                elevator->floor--;
            }
            sleep(1);
        }

        // Lock the elevator mutex
        pthread_mutex_lock(&elevator->mutex);

        // Let the passenger know that the elevator has arrived
        pthread_cond_signal(&passengers[elevator->floor].cond);

        // Wait for the passenger to exit the elevator
        pthread_cond_wait(&elevator->cond, &elevator->mutex);

        // Set the elevator state to idle
        elevator->state = ELEVATOR_IDLE;

        // Unlock the elevator mutex
        pthread_mutex_unlock(&elevator->mutex);
    }

    return NULL;
}

// Passenger thread function
void *passenger_thread(void *arg) {
    passenger_t *passenger = (passenger_t *)arg;

    // Lock the passengers mutex
    pthread_mutex_lock(&passengers_mutex);

    // Wait for the elevator to arrive
    pthread_cond_wait(&passenger->cond, &passengers_mutex);

    // Unlock the passengers mutex
    pthread_mutex_unlock(&passengers_mutex);

    // Lock the elevator mutex
    pthread_mutex_lock(&elevators[passenger->floor].mutex);

    // Enter the elevator
    elevators[passenger->floor].state = ELEVATOR_MOVING_UP;

    // Unlock the elevator mutex
    pthread_mutex_unlock(&elevators[passenger->floor].mutex);

    // Signal the elevator that the passenger has entered
    pthread_cond_signal(&elevators[passenger->floor].cond);

    // Wait for the elevator to reach the passenger's destination
    pthread_cond_wait(&passenger->cond, &passenger->mutex);

    // Lock the elevator mutex
    pthread_mutex_lock(&elevators[passenger->floor].mutex);

    // Exit the elevator
    elevators[passenger->floor].state = ELEVATOR_IDLE;

    // Unlock the elevator mutex
    pthread_mutex_unlock(&elevators[passenger->floor].mutex);

    return NULL;
}

// Main function
int main() {
    // Initialize the elevators
    init_elevators();

    // Initialize the passengers
    init_passengers();

    // Create the elevator threads
    pthread_t elevator_threads[NUM_ELEVATORS];
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_create(&elevator_threads[i], NULL, elevator_thread, &elevators[i]);
    }

    // Create the passenger threads
    pthread_t passenger_threads[MAX_PASSENGERS];
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        pthread_create(&passenger_threads[i], NULL, passenger_thread, &passengers[i]);
    }

    // Join the elevator threads
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_join(elevator_threads[i], NULL);
    }

    // Join the passenger threads
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        pthread_join(passenger_threads[i], NULL);
    }

    return 0;
}