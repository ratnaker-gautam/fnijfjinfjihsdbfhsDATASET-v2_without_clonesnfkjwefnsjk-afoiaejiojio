//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 2
#define ELEVATOR_CAPACITY 5
#define REQUEST_ARRIVAL_RATE 10
#define REQUEST_DEPARTURE_RATE 10

typedef struct {
    int floor;
    int direction; // 1 = up, -1 = down
} request_t;

typedef struct {
    int current_floor;
    int next_floor;
    int direction; // 1 = up, -1 = down
    int num_passengers;
    request_t *passengers[ELEVATOR_CAPACITY];
} elevator_t;

elevator_t elevators[NUM_ELEVATORS];
request_t *requests[NUM_FLOORS];

pthread_mutex_t elevator_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t elevator_cond = PTHREAD_COND_INITIALIZER;

void *elevator_thread(void *arg) {
    int elevator_id = (int) arg;

    while (1) {
        pthread_mutex_lock(&elevator_mutex);

        // Wait for a request
        while (elevators[elevator_id].num_passengers == 0) {
            pthread_cond_wait(&elevator_cond, &elevator_mutex);
        }

        // Get the next request
        request_t *request = elevators[elevator_id].passengers[elevators[elevator_id].num_passengers - 1];
        elevators[elevator_id].num_passengers--;

        // Move the elevator to the request's floor
        while (elevators[elevator_id].current_floor != request->floor) {
            if (elevators[elevator_id].current_floor < request->floor) {
                elevators[elevator_id].current_floor++;
            } else {
                elevators[elevator_id].current_floor--;
            }
        }

        // Open the elevator doors and let the passenger out
        printf("Elevator %d arrived at floor %d\n", elevator_id, elevators[elevator_id].current_floor);
        free(request);

        // Close the elevator doors and move to the next floor
        elevators[elevator_id].next_floor = elevators[elevator_id].direction == 1 ? elevators[elevator_id].current_floor + 1 : elevators[elevator_id].current_floor - 1;
        pthread_mutex_unlock(&elevator_mutex);
    }

    return NULL;
}

void *request_thread(void *arg) {
    int floor = (int) arg;

    while (1) {
        // Generate a random request
        request_t *request = malloc(sizeof(request_t));
        request->floor = floor;
        request->direction = rand() % 2 ? 1 : -1;

        // Add the request to the queue
        pthread_mutex_lock(&elevator_mutex);
        requests[floor] = request;
        pthread_cond_signal(&elevator_cond);
        pthread_mutex_unlock(&elevator_mutex);

        // Sleep for a random amount of time
        sleep(rand() % REQUEST_ARRIVAL_RATE);
    }

    return NULL;
}

int main() {
    // Initialize the elevators
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = 0;
        elevators[i].next_floor = 1;
        elevators[i].direction = 1;
        elevators[i].num_passengers = 0;
    }

    // Initialize the requests
    for (int i = 0; i < NUM_FLOORS; i++) {
        requests[i] = NULL;
    }

    // Create the elevator threads
    pthread_t elevator_threads[NUM_ELEVATORS];
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_create(&elevator_threads[i], NULL, elevator_thread, (void *) i);
    }

    // Create the request threads
    pthread_t request_threads[NUM_FLOORS];
    for (int i = 0; i < NUM_FLOORS; i++) {
        pthread_create(&request_threads[i], NULL, request_thread, (void *) i);
    }

    // Join the threads
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_join(elevator_threads[i], NULL);
    }

    for (int i = 0; i < NUM_FLOORS; i++) {
        pthread_join(request_threads[i], NULL);
    }

    return 0;
}