//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 2
#define MAX_PASSENGERS 5

typedef struct {
    int floor;
    int direction;
    int num_passengers;
} Request;

typedef struct {
    pthread_mutex_t mutex;
    pthread_cond_t cond;
    Request* requests[NUM_FLOORS];
} Elevator;

Elevator elevators[NUM_ELEVATORS];

void init_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_mutex_init(&elevators[i].mutex, NULL);
        pthread_cond_init(&elevators[i].cond, NULL);
        for (int j = 0; j < NUM_FLOORS; j++) {
            elevators[i].requests[j] = NULL;
        }
    }
}

void destroy_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_mutex_destroy(&elevators[i].mutex);
        pthread_cond_destroy(&elevators[i].cond);
    }
}

void add_request(int floor, int direction, int num_passengers) {
    pthread_mutex_lock(&elevators[0].mutex);
    Request* request = malloc(sizeof(Request));
    request->floor = floor;
    request->direction = direction;
    request->num_passengers = num_passengers;
    elevators[0].requests[floor] = request;
    pthread_cond_signal(&elevators[0].cond);
    pthread_mutex_unlock(&elevators[0].mutex);
}

void* elevator_thread(void* arg) {
    int elevator_id = (int)arg;
    while (1) {
        pthread_mutex_lock(&elevators[elevator_id].mutex);
        while (elevators[elevator_id].requests[0] == NULL) {
            pthread_cond_wait(&elevators[elevator_id].cond, &elevators[elevator_id].mutex);
        }
        Request* request = elevators[elevator_id].requests[0];
        elevators[elevator_id].requests[0] = NULL;
        pthread_mutex_unlock(&elevators[elevator_id].mutex);

        // Move the elevator to the requested floor
        printf("Elevator %d moving to floor %d\n", elevator_id, request->floor);
        // ...

        // Pick up the passengers
        printf("Elevator %d picking up %d passengers on floor %d\n", elevator_id, request->num_passengers, request->floor);
        // ...

        // Move the elevator to the requested direction
        printf("Elevator %d moving %s to floor %d\n", elevator_id, request->direction == 1 ? "up" : "down", request->floor);
        // ...

        // Drop off the passengers
        printf("Elevator %d dropping off %d passengers on floor %d\n", elevator_id, request->num_passengers, request->floor);
        // ...

        free(request);
    }
    return NULL;
}

int main() {
    init_elevators();

    // Create elevator threads
    pthread_t elevator_threads[NUM_ELEVATORS];
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_create(&elevator_threads[i], NULL, elevator_thread, (void*)i);
    }

    // Add some requests
    add_request(2, 1, 3);
    add_request(5, -1, 2);
    add_request(7, 1, 1);

    // Wait for elevator threads to finish
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_join(elevator_threads[i], NULL);
    }

    destroy_elevators();

    return 0;
}