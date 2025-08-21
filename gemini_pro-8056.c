//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <time.h>

// Elevator states
#define IDLE 0
#define UP 1
#define DOWN 2

// Elevator directions
#define NO_DIR 0
#define UP_DIR 1
#define DOWN_DIR 2

// Number of floors
#define NUM_FLOORS 10

// Number of elevators
#define NUM_ELEVATORS 2

// Capacity of each elevator
#define ELEVATOR_CAPACITY 4

// Time it takes for an elevator to move one floor
#define FLOOR_TIME 1

// Random seed
#define RANDOM_SEED time(NULL)

// Elevator struct
typedef struct Elevator {
    int state;
    int direction;
    int current_floor;
    int destination_floor;
    int num_passengers;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} Elevator;

// Elevator array
Elevator elevators[NUM_ELEVATORS];

// Passenger struct
typedef struct Passenger {
    int start_floor;
    int destination_floor;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} Passenger;

// Passenger array
Passenger passengers[10];

// Passenger thread function
void *passenger_thread(void *arg) {
    Passenger *passenger = (Passenger *)arg;

    // Wait for an elevator to arrive
    pthread_mutex_lock(&passenger->mutex);
    while (1) {
        for (int i = 0; i < NUM_ELEVATORS; i++) {
            Elevator *elevator = &elevators[i];

            // Check if the elevator is idle and going in the right direction
            if (elevator->state == IDLE && (elevator->direction == NO_DIR || elevator->direction == passenger->destination_floor)) {
                // Request the elevator
                pthread_mutex_lock(&elevator->mutex);
                elevator->destination_floor = passenger->destination_floor;
                elevator->state = UP;
                pthread_cond_signal(&elevator->cond);
                pthread_mutex_unlock(&elevator->mutex);

                // Wait for the elevator to arrive
                pthread_cond_wait(&passenger->cond, &passenger->mutex);

                // Board the elevator
                pthread_mutex_lock(&elevator->mutex);
                elevator->num_passengers++;
                pthread_mutex_unlock(&elevator->mutex);

                // Wait for the elevator to reach the destination floor
                pthread_cond_wait(&passenger->cond, &passenger->mutex);

                // Exit the elevator
                pthread_mutex_lock(&elevator->mutex);
                elevator->num_passengers--;
                if (elevator->num_passengers == 0) {
                    elevator->state = IDLE;
                    elevator->direction = NO_DIR;
                }
                pthread_mutex_unlock(&elevator->mutex);

                // Signal the elevator that it is free to go
                pthread_cond_signal(&elevator->cond);

                // Exit the thread
                pthread_mutex_unlock(&passenger->mutex);
                return NULL;
            }
        }

        // No elevator is available, wait for a while
        pthread_cond_wait(&passenger->cond, &passenger->mutex);
    }
}

// Elevator thread function
void *elevator_thread(void *arg) {
    Elevator *elevator = (Elevator *)arg;

    while (1) {
        // Wait for a passenger to request the elevator
        pthread_mutex_lock(&elevator->mutex);
        while (elevator->state == IDLE) {
            pthread_cond_wait(&elevator->cond, &elevator->mutex);
        }

        // Move the elevator to the passenger's floor
        while (elevator->current_floor != elevator->destination_floor) {
            if (elevator->destination_floor > elevator->current_floor) {
                elevator->direction = UP_DIR;
                elevator->current_floor++;
            } else {
                elevator->direction = DOWN_DIR;
                elevator->current_floor--;
            }

            // Wait for a while to simulate the movement
            sleep(FLOOR_TIME);
        }

        // Open the doors and let the passengers in
        elevator->state = IDLE;
        elevator->direction = NO_DIR;

        // Signal the passengers that the elevator has arrived
        pthread_cond_broadcast(&elevator->cond);

        // Wait for the passengers to exit the elevator
        while (elevator->num_passengers > 0) {
            pthread_cond_wait(&elevator->cond, &elevator->mutex);
        }

        // Close the doors and move on to the next floor
        elevator->state = UP;
        elevator->direction = UP_DIR;
        elevator->destination_floor = elevator->current_floor + 1;

        // Wait for a while to simulate the movement
        sleep(FLOOR_TIME);

        // Repeat the process
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(RANDOM_SEED);

    // Initialize the elevators
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        Elevator *elevator = &elevators[i];

        elevator->state = IDLE;
        elevator->direction = NO_DIR;
        elevator->current_floor = 0;
        elevator->destination_floor = 0;
        elevator->num_passengers = 0;
        pthread_mutex_init(&elevator->mutex, NULL);
        pthread_cond_init(&elevator->cond, NULL);
    }

    // Initialize the passengers
    for (int i = 0; i < 10; i++) {
        Passenger *passenger = &passengers[i];

        passenger->start_floor = rand() % NUM_FLOORS;
        passenger->destination_floor = rand() % NUM_FLOORS;
        pthread_mutex_init(&passenger->mutex, NULL);
        pthread_cond_init(&passenger->cond, NULL);
    }

    // Create the elevator threads
    pthread_t elevator_threads[NUM_ELEVATORS];
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_create(&elevator_threads[i], NULL, elevator_thread, &elevators[i]);
    }

    // Create the passenger threads
    pthread_t passenger_threads[10];
    for (int i = 0; i < 10; i++) {
        pthread_create(&passenger_threads[i], NULL, passenger_thread, &passengers[i]);
    }

    // Join the elevator threads
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_join(elevator_threads[i], NULL);
    }

    // Join the passenger threads
    for (int i = 0; i < 10; i++) {
        pthread_join(passenger_threads[i], NULL);
    }

    return 0;
}