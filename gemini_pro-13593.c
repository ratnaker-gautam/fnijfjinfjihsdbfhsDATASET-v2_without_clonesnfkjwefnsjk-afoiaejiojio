//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: energetic
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 5
#define MAX_PASSENGERS 10

typedef struct {
    int floor;
    int direction;
    int num_passengers;
} Elevator;

typedef struct {
    int floor;
    int direction;
} Passenger;

pthread_mutex_t elevator_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t elevator_cond = PTHREAD_COND_INITIALIZER;

Elevator elevators[NUM_ELEVATORS];
Passenger passengers[MAX_PASSENGERS];

void *elevator_thread(void *arg) {
    Elevator *elevator = (Elevator *)arg;

    while (true) {
        pthread_mutex_lock(&elevator_mutex);

        while (elevator->num_passengers == 0) {
            pthread_cond_wait(&elevator_cond, &elevator_mutex);
        }

        pthread_mutex_unlock(&elevator_mutex);

        while (elevator->num_passengers > 0) {
            // Move the elevator one floor in the current direction.
            elevator->floor += elevator->direction;

            // Check if there are any passengers waiting at this floor.
            for (int i = 0; i < MAX_PASSENGERS; i++) {
                if (passengers[i].floor == elevator->floor && passengers[i].direction == elevator->direction) {
                    // Add the passenger to the elevator.
                    elevator->num_passengers++;

                    // Remove the passenger from the list of waiting passengers.
                    passengers[i].floor = -1;
                    passengers[i].direction = -1;
                }
            }

            // Check if the elevator has reached its destination floor.
            if (elevator->floor == 0 || elevator->floor == NUM_FLOORS - 1) {
                // Reverse the elevator's direction.
                elevator->direction = -elevator->direction;
            }

            // Sleep for a short period of time to simulate the elevator moving.
            usleep(100000);
        }
    }

    return NULL;
}

void *passenger_thread(void *arg) {
    Passenger *passenger = (Passenger *)arg;

    while (true) {
        // Sleep for a random period of time to simulate the passenger waiting for an elevator.
        usleep(rand() % 1000000);

        pthread_mutex_lock(&elevator_mutex);

        // Find an elevator that is going in the same direction as the passenger.
        for (int i = 0; i < NUM_ELEVATORS; i++) {
            if (elevators[i].direction == passenger->direction) {
                // Add the passenger to the elevator.
                elevators[i].num_passengers++;

                // Signal the elevator that it has a new passenger.
                pthread_cond_signal(&elevator_cond);

                pthread_mutex_unlock(&elevator_mutex);

                break;
            }
        }
    }

    return NULL;
}

int main() {
    // Initialize the elevators.
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].floor = 0;
        elevators[i].direction = 1;
        elevators[i].num_passengers = 0;
    }

    // Initialize the passengers.
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        passengers[i].floor = rand() % NUM_FLOORS;
        passengers[i].direction = rand() % 2;
    }

    // Create the elevator threads.
    pthread_t elevator_threads[NUM_ELEVATORS];
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_create(&elevator_threads[i], NULL, elevator_thread, &elevators[i]);
    }

    // Create the passenger threads.
    pthread_t passenger_threads[MAX_PASSENGERS];
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        pthread_create(&passenger_threads[i], NULL, passenger_thread, &passengers[i]);
    }

    // Join the elevator threads.
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_join(elevator_threads[i], NULL);
    }

    // Join the passenger threads.
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        pthread_join(passenger_threads[i], NULL);
    }

    return 0;
}