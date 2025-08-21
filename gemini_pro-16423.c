//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 2
#define MAX_PASSENGERS 10

typedef struct {
    int floor;
    int direction;
    int num_passengers;
} elevator_t;

typedef struct {
    sem_t semaphore;
    int floor;
    int direction;
    int num_passengers;
} request_t;

elevator_t elevators[NUM_ELEVATORS];
request_t requests[NUM_FLOORS];

void init_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].floor = 0;
        elevators[i].direction = 1;
        elevators[i].num_passengers = 0;
    }
}

void init_requests() {
    for (int i = 0; i < NUM_FLOORS; i++) {
        sem_init(&requests[i].semaphore, 0, 0);
        requests[i].floor = i;
        requests[i].direction = 0;
        requests[i].num_passengers = 0;
    }
}

void *elevator_thread(void *arg) {
    int elevator_id = *(int *)arg;
    while (1) {
        // Check for requests at the current floor
        if (requests[elevators[elevator_id].floor].num_passengers > 0) {
            // Pick up passengers
            elevators[elevator_id].num_passengers += requests[elevators[elevator_id].floor].num_passengers;
            requests[elevators[elevator_id].floor].num_passengers = 0;
            // Update direction
            elevators[elevator_id].direction = requests[elevators[elevator_id].floor].direction;
        }

        // Move to the next floor
        if (elevators[elevator_id].direction == 1) {
            elevators[elevator_id].floor++;
        } else {
            elevators[elevator_id].floor--;
        }

        // Drop off passengers
        if (elevators[elevator_id].num_passengers > 0) {
            elevators[elevator_id].num_passengers--;
        }

        // Check for requests at the next floor
        if (requests[elevators[elevator_id].floor].num_passengers > 0) {
            // Pick up passengers
            elevators[elevator_id].num_passengers += requests[elevators[elevator_id].floor].num_passengers;
            requests[elevators[elevator_id].floor].num_passengers = 0;
            // Update direction
            elevators[elevator_id].direction = requests[elevators[elevator_id].floor].direction;
        }
    }
    return NULL;
}

void *request_thread(void *arg) {
    int floor = *(int *)arg;
    while (1) {
        // Wait for a passenger to request the elevator
        sem_wait(&requests[floor].semaphore);

        // Pick a random direction
        requests[floor].direction = rand() % 2;

        // Add a passenger to the request
        requests[floor].num_passengers++;
    }
    return NULL;
}

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Initialize elevators and requests
    init_elevators();
    init_requests();

    // Create elevator threads
    pthread_t elevator_threads[NUM_ELEVATORS];
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_create(&elevator_threads[i], NULL, elevator_thread, &i);
    }

    // Create request threads
    pthread_t request_threads[NUM_FLOORS];
    for (int i = 0; i < NUM_FLOORS; i++) {
        pthread_create(&request_threads[i], NULL, request_thread, &i);
    }

    // Join elevator threads
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_join(elevator_threads[i], NULL);
    }

    // Join request threads
    for (int i = 0; i < NUM_FLOORS; i++) {
        pthread_join(request_threads[i], NULL);
    }

    return 0;
}