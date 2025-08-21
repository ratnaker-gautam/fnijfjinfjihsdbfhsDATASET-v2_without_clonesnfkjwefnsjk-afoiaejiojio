//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 2
#define MAX_PASSENGERS 10
#define MAX_TIME_WAIT 5

typedef struct {
    int floor;
    int direction;
    int num_passengers;
} Elevator;

typedef struct {
    int floor;
    int destination;
} Passenger;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond_elevators = PTHREAD_COND_INITIALIZER;
pthread_cond_t cond_passengers = PTHREAD_COND_INITIALIZER;

Elevator elevators[NUM_ELEVATORS];
Passenger passengers[MAX_PASSENGERS];
int num_passengers_waiting = 0;

void *elevator_thread(void *arg) {
    int elevator_id = (int) arg;
    while (1) {
        pthread_mutex_lock(&mutex);
        while (elevators[elevator_id].num_passengers == 0) {
            pthread_cond_wait(&cond_elevators, &mutex);
        }
        pthread_mutex_unlock(&mutex);

        while (elevators[elevator_id].num_passengers > 0) {
            // Move the elevator to the next floor
            if (elevators[elevator_id].direction == 1) {
                elevators[elevator_id].floor++;
            } else {
                elevators[elevator_id].floor--;
            }

            // Check if there are any passengers waiting on this floor
            for (int i = 0; i < num_passengers_waiting; i++) {
                if (passengers[i].floor == elevators[elevator_id].floor) {
                    // Add the passenger to the elevator
                    elevators[elevator_id].num_passengers++;
                    passengers[i].destination = -1;
                    num_passengers_waiting--;

                    // Wake up any waiting passengers
                    pthread_cond_signal(&cond_passengers);
                }
            }

            // Check if any passengers want to get off the elevator
            for (int i = 0; i < elevators[elevator_id].num_passengers; i++) {
                if (passengers[i].destination == elevators[elevator_id].floor) {
                    // Remove the passenger from the elevator
                    elevators[elevator_id].num_passengers--;
                    passengers[i].floor = -1;

                    // Wake up any waiting passengers
                    pthread_cond_signal(&cond_passengers);
                }
            }

            // If there are no more passengers on the elevator, wait for a new request
            if (elevators[elevator_id].num_passengers == 0) {
                pthread_mutex_lock(&mutex);
                pthread_cond_wait(&cond_elevators, &mutex);
                pthread_mutex_unlock(&mutex);
            }
        }
    }
    return NULL;
}

void *passenger_thread(void *arg) {
    int passenger_id = (int) arg;
    while (1) {
        // Generate a random floor and destination
        int floor = rand() % NUM_FLOORS;
        int destination = rand() % NUM_FLOORS;
        while (floor == destination) {
            destination = rand() % NUM_FLOORS;
        }

        // Wait for an elevator to arrive
        pthread_mutex_lock(&mutex);
        while (num_passengers_waiting >= MAX_PASSENGERS || (elevators[0].floor != floor && elevators[1].floor != floor)) {
            pthread_cond_wait(&cond_passengers, &mutex);
        }
        pthread_mutex_unlock(&mutex);

        // Add the passenger to the list of waiting passengers
        passengers[num_passengers_waiting].floor = floor;
        passengers[num_passengers_waiting].destination = destination;
        num_passengers_waiting++;

        // Wake up any waiting elevators
        pthread_cond_signal(&cond_elevators);

        // Wait for the elevator to arrive
        pthread_mutex_lock(&mutex);
        while (passengers[passenger_id].destination != -1) {
            pthread_cond_wait(&cond_passengers, &mutex);
        }
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

int main() {
    // Initialize the elevators
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].floor = 0;
        elevators[i].direction = 1;
        elevators[i].num_passengers = 0;
    }

    // Create the elevator threads
    pthread_t elevator_threads[NUM_ELEVATORS];
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_create(&elevator_threads[i], NULL, elevator_thread, (void *) i);
    }

    // Create the passenger threads
    pthread_t passenger_threads[MAX_PASSENGERS];
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        pthread_create(&passenger_threads[i], NULL, passenger_thread, (void *) i);
    }

    // Join the threads
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_join(elevator_threads[i], NULL);
    }
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        pthread_join(passenger_threads[i], NULL);
    }

    return 0;
}