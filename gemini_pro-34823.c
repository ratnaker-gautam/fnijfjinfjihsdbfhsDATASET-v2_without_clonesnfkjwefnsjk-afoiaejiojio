//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 2
#define MAX_PASSENGERS 4

typedef struct {
    int floor;
    int destination;
    pthread_mutex_t lock;
} passenger_t;

typedef struct {
    int current_floor;
    int direction;
    passenger_t passengers[MAX_PASSENGERS];
    pthread_mutex_t lock;
} elevator_t;

elevator_t elevators[NUM_ELEVATORS];

void init_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = 0;
        elevators[i].direction = 1;
        for (int j = 0; j < MAX_PASSENGERS; j++) {
            elevators[i].passengers[j].floor = -1;
            elevators[i].passengers[j].destination = -1;
            pthread_mutex_init(&elevators[i].passengers[j].lock, NULL);
        }
        pthread_mutex_init(&elevators[i].lock, NULL);
    }
}

void *elevator_thread(void *arg) {
    int elevator_id = *(int *)arg;
    elevator_t *elevator = &elevators[elevator_id];

    while (1) {
        // Check if there are any passengers waiting at the current floor
        for (int i = 0; i < MAX_PASSENGERS; i++) {
            pthread_mutex_lock(&elevator->passengers[i].lock);
            if (elevator->passengers[i].floor == elevator->current_floor && elevator->passengers[i].destination != -1) {
                // Passenger is waiting at the current floor, add them to the elevator
                elevator->passengers[i].floor = -1;
                elevator->passengers[i].destination = -1;
                pthread_mutex_unlock(&elevator->passengers[i].lock);
            } else {
                pthread_mutex_unlock(&elevator->passengers[i].lock);
            }
        }

        // Move the elevator to the next floor
        if (elevator->direction == 1) {
            elevator->current_floor++;
            if (elevator->current_floor == NUM_FLOORS) {
                elevator->direction = -1;
            }
        } else {
            elevator->current_floor--;
            if (elevator->current_floor == 0) {
                elevator->direction = 1;
            }
        }

        // Check if there are any passengers waiting at the next floor
        for (int i = 0; i < MAX_PASSENGERS; i++) {
            pthread_mutex_lock(&elevator->passengers[i].lock);
            if (elevator->passengers[i].floor == -1 && elevator->passengers[i].destination == elevator->current_floor) {
                // Passenger is waiting at the next floor, remove them from the elevator
                elevator->passengers[i].floor = elevator->current_floor;
                elevator->passengers[i].destination = -1;
                pthread_mutex_unlock(&elevator->passengers[i].lock);
            } else {
                pthread_mutex_unlock(&elevator->passengers[i].lock);
            }
        }
    }
}

void *passenger_thread(void *arg) {
    passenger_t *passenger = (passenger_t *)arg;

    // Wait for the elevator to arrive at the passenger's floor
    while (1) {
        pthread_mutex_lock(&passenger->lock);
        if (passenger->floor == -1) {
            // Elevator has arrived, break out of the loop
            break;
        }
        pthread_mutex_unlock(&passenger->lock);
    }

    // Get on the elevator
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_mutex_lock(&elevators[i].lock);
        for (int j = 0; j < MAX_PASSENGERS; j++) {
            if (elevators[i].passengers[j].floor == -1 && elevators[i].passengers[j].destination == -1) {
                // Found an empty spot in the elevator, add the passenger
                elevators[i].passengers[j].floor = passenger->floor;
                elevators[i].passengers[j].destination = passenger->destination;
                pthread_mutex_unlock(&elevators[i].lock);
                break;
            }
        }
        pthread_mutex_unlock(&elevators[i].lock);
    }

    // Wait for the elevator to arrive at the passenger's destination
    while (1) {
        pthread_mutex_lock(&passenger->lock);
        if (passenger->destination == -1) {
            // Passenger has reached their destination, break out of the loop
            break;
        }
        pthread_mutex_unlock(&passenger->lock);
    }

    // Get off the elevator
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_mutex_lock(&elevators[i].lock);
        for (int j = 0; j < MAX_PASSENGERS; j++) {
            if (elevators[i].passengers[j].floor == -1 && elevators[i].passengers[j].destination == -1) {
                // Found the passenger in the elevator, remove them
                elevators[i].passengers[j].floor = -1;
                pthread_mutex_unlock(&elevators[i].lock);
                break;
            }
        }
        pthread_mutex_unlock(&elevators[i].lock);
    }
}

int main() {
    // Initialize the elevators
    init_elevators();

    // Create the elevator threads
    pthread_t elevator_threads[NUM_ELEVATORS];
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_create(&elevator_threads[i], NULL, elevator_thread, &i);
    }

    // Create the passenger threads
    pthread_t passenger_threads[NUM_FLOORS * 2];
    int passenger_count = 0;
    for (int i = 0; i < NUM_FLOORS; i++) {
        for (int j = 0; j < 2; j++) {
            passenger_t *passenger = malloc(sizeof(passenger_t));
            passenger->floor = i;
            passenger->destination = (i + 1) % NUM_FLOORS;
            pthread_mutex_init(&passenger->lock, NULL);
            pthread_create(&passenger_threads[passenger_count++], NULL, passenger_thread, passenger);
        }
    }

    // Join the threads
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_join(elevator_threads[i], NULL);
    }
    for (int i = 0; i < passenger_count; i++) {
        pthread_join(passenger_threads[i], NULL);
    }

    return 0;
}