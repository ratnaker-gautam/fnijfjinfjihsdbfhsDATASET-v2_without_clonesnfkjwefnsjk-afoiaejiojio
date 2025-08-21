//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_FLOORS 10
#define MAX_CAPACITY 5

typedef struct {
    int currentFloor;
    int requests[MAX_FLOORS];
    int numRequests;
    pthread_mutex_t lock;
    sem_t semaphores[MAX_FLOORS];
} Elevator;

Elevator elevator;

void* elevator_function(void* arg) {
    while (1) {
        for (int i = 0; i < MAX_FLOORS; ++i) {
            pthread_mutex_lock(&elevator.lock);
            if (elevator.requests[i] > 0) {
                printf("Elevator is moving to floor %d\n", i);
                // Proceeding to the requested floor
                sleep(2); // Simulating travel time
                elevator.requests[i]--;
                printf("Elevator has arrived at floor %d\n", i);
                sem_post(&elevator.semaphores[i]);
            }
            pthread_mutex_unlock(&elevator.lock);
        }
    }
    return NULL;
}

void request_elevator(int floor) {
    if (floor < 0 || floor >= MAX_FLOORS) {
        printf("Invalid floor request!\n");
        return;
    }

    pthread_mutex_lock(&elevator.lock);
    elevator.requests[floor]++;
    printf("Requesting elevator to floor %d\n", floor);
    pthread_mutex_unlock(&elevator.lock);
}

void initialize_elevator() {
    elevator.currentFloor = 0;
    elevator.numRequests = 0;
    pthread_mutex_init(&elevator.lock, NULL);
    for (int i = 0; i < MAX_FLOORS; ++i) {
        elevator.requests[i] = 0;
        sem_init(&elevator.semaphores[i], 0, 0);
    }
}

void clean_up() {
    pthread_mutex_destroy(&elevator.lock);
    for (int i = 0; i < MAX_FLOORS; ++i) {
        sem_destroy(&elevator.semaphores[i]);
    }
}

void* user_function(void* arg) {
    int floor = rand() % MAX_FLOORS;
    request_elevator(floor);
    sem_wait(&elevator.semaphores[floor]);
    printf("User arrived at floor %d!\n", floor);
    return NULL;
}

int main() {
    srand(time(NULL));
    initialize_elevator();

    pthread_t elevator_thread;
    pthread_create(&elevator_thread, NULL, elevator_function, NULL);

    pthread_t users[10];
    for (int i = 0; i < 10; i++) {
        pthread_create(&users[i], NULL, user_function, NULL);
        sleep(1); // Simulate time between user requests
    }

    for (int i = 0; i < 10; i++) {
        pthread_join(users[i], NULL);
    }

    // Cleanup
    pthread_cancel(elevator_thread);
    pthread_join(elevator_thread, NULL);
    clean_up();

    printf("Elevator simulation completed.\n");
    return 0;
}