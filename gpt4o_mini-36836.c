//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <stdbool.h>
#include <time.h>

#define MAX_FLOORS 10
#define ELEVATOR_CAPACITY 5

typedef struct {
    int requested_floors[MAX_FLOORS];
    int floor_requests;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} Elevator;

Elevator elevator;

void* elevator_function(void* arg) {
    int current_floor = 0;
    
    while (true) {
        pthread_mutex_lock(&elevator.mutex);
        
        while (elevator.floor_requests == 0) {
            pthread_cond_wait(&elevator.cond, &elevator.mutex);
        }

        // Serve the next requested floor
        int next_floor = -1;
        for (int i = 0; i < MAX_FLOORS; i++) {
            if (elevator.requested_floors[i] > 0) {
                next_floor = i;
                break;
            }
        }

        elevator.requested_floors[next_floor]--;
        elevator.floor_requests--;
        pthread_mutex_unlock(&elevator.mutex);

        printf("Elevator moving to floor %d...\n", next_floor);
        sleep(1);  // Simulate time taken to move to the floor
        printf("Elevator arrived at floor %d.\n", next_floor);
    }
    
    return NULL;
}

void request_floor(int floor) {
    pthread_mutex_lock(&elevator.mutex);
    
    if (elevator.floor_requests < ELEVATOR_CAPACITY) {
        elevator.requested_floors[floor]++;
        elevator.floor_requests++;
        printf("Requesting floor %d\n", floor);
        pthread_cond_signal(&elevator.cond);
    } else {
        printf("Elevator is full. Cannot request floor %d\n", floor);
    }

    pthread_mutex_unlock(&elevator.mutex);
}

int main() {
    // Initialize elevator
    elevator.floor_requests = 0;
    pthread_mutex_init(&elevator.mutex, NULL);
    pthread_cond_init(&elevator.cond, NULL);
    for (int i = 0; i < MAX_FLOORS; i++) {
        elevator.requested_floors[i] = 0;
    }

    pthread_t elevator_thread;
    pthread_create(&elevator_thread, NULL, elevator_function, NULL);

    // Simulate floor requests
    srand(time(NULL));
    for (int i = 0; i < 20; i++) {
        int random_floor = rand() % MAX_FLOORS;
        request_floor(random_floor);
        sleep(rand() % 3); // Random delay between requests
    }

    pthread_join(elevator_thread, NULL);

    // Clean up
    pthread_mutex_destroy(&elevator.mutex);
    pthread_cond_destroy(&elevator.cond);

    return 0;
}