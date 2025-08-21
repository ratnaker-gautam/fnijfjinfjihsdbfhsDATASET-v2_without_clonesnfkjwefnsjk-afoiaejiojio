//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <stdbool.h>

#define MAX_FLOORS 10
#define NUM_USERS 5

typedef struct {
    int floor;  // User requested floor
    int user_id; // User's identifier
} UserRequest;

typedef struct {
    UserRequest requests[MAX_FLOORS];
    int request_count;
    pthread_mutex_t lock;
    pthread_cond_t cond;
} Elevator;

Elevator elevator;

void initialize_elevator() {
    elevator.request_count = 0;
    pthread_mutex_init(&elevator.lock, NULL);
    pthread_cond_init(&elevator.cond, NULL);
}

void* request_elevator(void* arg) {
    int user_id = *(int*)arg;
    int requested_floor = rand() % MAX_FLOORS;

    pthread_mutex_lock(&elevator.lock);
    elevator.requests[elevator.request_count].floor = requested_floor;
    elevator.requests[elevator.request_count].user_id = user_id;
    elevator.request_count++;
    printf("User %d requested elevator to floor %d\n", user_id, requested_floor);
    pthread_cond_signal(&elevator.cond);
    pthread_mutex_unlock(&elevator.lock);

    return NULL;
}

void* elevator_operate(void* arg) {
    while (true) {
        pthread_mutex_lock(&elevator.lock);
        while (elevator.request_count == 0) {
            pthread_cond_wait(&elevator.cond, &elevator.lock);
        }

        for (int i = 0; i < elevator.request_count; i++) {
            UserRequest req = elevator.requests[i];
            printf("Elevator is going to floor %d to pick up user %d...\n", req.floor, req.user_id);
            sleep(1); // Simulating time taken to reach the floor
            printf("User %d arrived at floor %d.\n", req.user_id, req.floor);
        }
        
        // Reset the request count
        elevator.request_count = 0;
        pthread_mutex_unlock(&elevator.lock);
    }
    return NULL;
}

int main() {
    srand(time(NULL)); // Seed random number generator
    initialize_elevator();

    pthread_t elevator_thread;
    pthread_create(&elevator_thread, NULL, elevator_operate, NULL);

    pthread_t user_threads[NUM_USERS];
    int user_ids[NUM_USERS];

    for (int i = 0; i < NUM_USERS; i++) {
        user_ids[i] = i + 1;
        pthread_create(&user_threads[i], NULL, request_elevator, &user_ids[i]);
        sleep(rand() % 3); // Random delay between user requests
    }

    // Wait for user threads to finish
    for (int i = 0; i < NUM_USERS; i++) {
        pthread_join(user_threads[i], NULL);
    }

    // Stop the elevator thread (this is a simple example, in production more care would be taken)
    pthread_cancel(elevator_thread);
    pthread_join(elevator_thread, NULL);

    pthread_mutex_destroy(&elevator.lock);
    pthread_cond_destroy(&elevator.cond);

    return 0;
}