//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 4

typedef struct elevator {
    int floor;
    bool up;
    bool down;
    pthread_mutex_t lock;
    sem_t wait;
} elevator_t;

typedef struct request {
    int floor;
    bool up;
} request_t;

elevator_t elevators[NUM_ELEVATORS];
request_t requests[NUM_FLOORS];

pthread_mutex_t requests_lock;
sem_t requests_wait;

void init_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].floor = 0;
        elevators[i].up = false;
        elevators[i].down = false;
        pthread_mutex_init(&elevators[i].lock, NULL);
        sem_init(&elevators[i].wait, 0, 0);
    }
}

void init_requests() {
    for (int i = 0; i < NUM_FLOORS; i++) {
        requests[i].floor = i;
        requests[i].up = false;
    }
}

void *elevator_thread(void *arg) {
    elevator_t *elevator = (elevator_t *)arg;

    while (true) {
        // Wait for a request
        sem_wait(&elevator->wait);

        // Get the request
        pthread_mutex_lock(&requests_lock);
        request_t request = requests[elevator->floor];
        pthread_mutex_unlock(&requests_lock);

        // Move the elevator to the requested floor
        while (elevator->floor != request.floor) {
            if (request.floor > elevator->floor) {
                elevator->up = true;
                elevator->down = false;
                elevator->floor++;
            } else {
                elevator->up = false;
                elevator->down = true;
                elevator->floor--;
            }
        }

        // Open the elevator doors
        // ...

        // Wait for the passengers to get on and off
        // ...

        // Close the elevator doors
        // ...

        // Mark the request as completed
        pthread_mutex_lock(&requests_lock);
        requests[elevator->floor].up = false;
        pthread_mutex_unlock(&requests_lock);

        // Move the elevator to the next floor
        if (elevator->up) {
            elevator->floor++;
        } else if (elevator->down) {
            elevator->floor--;
        }
    }

    return NULL;
}

int main() {
    // Initialize the elevators and requests
    init_elevators();
    init_requests();

    // Create the elevator threads
    pthread_t elevator_threads[NUM_ELEVATORS];
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_create(&elevator_threads[i], NULL, elevator_thread, &elevators[i]);
    }

    // Wait for the elevator threads to finish
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_join(elevator_threads[i], NULL);
    }

    return 0;
}