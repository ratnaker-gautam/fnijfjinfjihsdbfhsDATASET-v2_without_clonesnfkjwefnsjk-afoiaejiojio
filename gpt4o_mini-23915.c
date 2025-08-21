//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <stdbool.h>

#define NUM_ELEVATORS 3
#define NUM_FLOORS 10

typedef struct {
    int id;
    int currentFloor;
    bool moving;
    pthread_mutex_t lock;
} Elevator;

typedef struct {
    int destinationFloor;
    int requestingFloor;
} Request;

Elevator elevators[NUM_ELEVATORS];
Request requestQueue[100];
int requestCount = 0;
pthread_mutex_t requestLock;

void* elevator_thread(void* arg) {
    Elevator* elevator = (Elevator*)arg;
    
    while (1) {
        pthread_mutex_lock(&requestLock);
        if (requestCount > 0) {
            Request request = requestQueue[--requestCount];
            pthread_mutex_unlock(&requestLock);
            
            elevator->moving = true;

            // Simulate moving to the requested floor
            while (elevator->currentFloor != request.destinationFloor) {
                if (elevator->currentFloor < request.destinationFloor) {
                    elevator->currentFloor++;
                } else {
                    elevator->currentFloor--;
                }
                printf("Elevator %d moving to floor %d\n", elevator->id, elevator->currentFloor);
                sleep(1); // Simulates time taken to move between floors
            }
            printf("Elevator %d has reached floor %d\n", elevator->id, elevator->currentFloor);
            elevator->moving = false;
        } else {
            pthread_mutex_unlock(&requestLock);
            usleep(500000); // Sleep for half a second when no request
        }
    }
    return NULL;
}

void request_elevator(int requestingFloor, int destinationFloor) {
    pthread_mutex_lock(&requestLock);
    if (requestCount < 100) {
        requestQueue[requestCount].requestingFloor = requestingFloor;
        requestQueue[requestCount].destinationFloor = destinationFloor;
        requestCount++;
        printf("Request for floor %d to %d added to queue\n", requestingFloor, destinationFloor);
    } else {
        printf("Request queue is full!\n");
    }
    pthread_mutex_unlock(&requestLock);
}

int main() {
    pthread_t elevatorThreads[NUM_ELEVATORS];
    pthread_mutex_init(&requestLock, NULL);
    
    // Initialize elevators
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].id = i;
        elevators[i].currentFloor = 0; // Ground floor
        elevators[i].moving = false;
        pthread_mutex_init(&elevators[i].lock, NULL);
        pthread_create(&elevatorThreads[i], NULL, elevator_thread, (void*)&elevators[i]);
    }

    // Simulate requests
    request_elevator(0, 5);
    sleep(2); // Simulate some delay before next request
    request_elevator(2, 8);
    sleep(2);
    request_elevator(1, 3);
    sleep(2);
    request_elevator(4, 0); // Request back to ground floor

    // Wait for elevators to finish - in a real application this would be more complex
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_cancel(elevatorThreads[i]); // Clean-up each elevator thread
    }
    
    // Clean-up
    pthread_mutex_destroy(&requestLock);
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_mutex_destroy(&elevators[i].lock);
    }

    printf("Elevator simulation finished.\n");
    return 0;
}