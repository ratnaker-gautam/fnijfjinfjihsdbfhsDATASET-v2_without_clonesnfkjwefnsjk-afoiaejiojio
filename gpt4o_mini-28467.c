//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_FLOORS 10
#define MAX_REQUESTS 100

typedef struct {
    int current_floor;
    int requested_floors[MAX_REQUESTS];
    int request_count;
    pthread_mutex_t lock;
} Elevator;

void init_elevator(Elevator *e) {
    e->current_floor = 1;
    e->request_count = 0;
    pthread_mutex_init(&e->lock, NULL);
}

void request_floor(Elevator *e, int floor) {
    pthread_mutex_lock(&e->lock);
    if (e->request_count < MAX_REQUESTS) {
        e->requested_floors[e->request_count++] = floor;
        printf("Floor %d requested.\n", floor);
    } else {
        printf("Request limit reached. Unable to request floor %d.\n", floor);
    }
    pthread_mutex_unlock(&e->lock);
}

void* operate_elevator(void *arg) {
    Elevator *e = (Elevator *)arg;

    while (1) {
        sleep(1); // Simulate time taken for elevator to operate

        pthread_mutex_lock(&e->lock);
        if (e->request_count > 0) {
            // Process the next requested floor
            int next_floor = e->requested_floors[0];

            // Move to the requested floor
            printf("Moving to floor %d.\n", next_floor);
            e->current_floor = next_floor;

            // Shift remaining requests
            for (int i = 1; i < e->request_count; ++i) {
                e->requested_floors[i - 1] = e->requested_floors[i];
            }
            e->request_count--;
            printf("Arrived at floor %d.\n", next_floor);
        }
        pthread_mutex_unlock(&e->lock);
    }
    return NULL;
}

void simulate_requests(Elevator *e) {
    for (int i = 0; i < 15; ++i) {
        int floor_request = (rand() % MAX_FLOORS) + 1;
        request_floor(e, floor_request);
        sleep(rand() % 2); // Random delay between requests
    }
}

int main() {
    Elevator elevator;
    pthread_t elevator_thread;

    srand(time(NULL));
    init_elevator(&elevator);
    
    pthread_create(&elevator_thread, NULL, operate_elevator, (void *)&elevator);
    
    simulate_requests(&elevator);
    
    // Let the elevator operate for a while
    sleep(20);

    // Cleanup
    pthread_cancel(elevator_thread);
    pthread_join(elevator_thread, NULL);
    pthread_mutex_destroy(&elevator.lock);

    return 0;
}