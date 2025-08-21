//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_FLOORS 10
#define MAX_CAPACITY 5

typedef struct {
    int currentFloor;
    int destinationFloor;
} Request;

typedef struct {
    Request requests[MAX_FLOORS * MAX_CAPACITY];
    int count;
    sem_t sem;
    pthread_mutex_t mutex;
} RequestQueue;

typedef struct {
    int currentFloor;
    int capacity;
    int id;
} Elevator;

RequestQueue requestQueue;
Elevator elevators[2];

void initializeRequestQueue() {
    requestQueue.count = 0;
    sem_init(&requestQueue.sem, 0, 0);
    pthread_mutex_init(&requestQueue.mutex, NULL);
}

void addRequest(int floor, int destination) {
    pthread_mutex_lock(&requestQueue.mutex);
    if (requestQueue.count < MAX_FLOORS * MAX_CAPACITY) {
        requestQueue.requests[requestQueue.count].currentFloor = floor;
        requestQueue.requests[requestQueue.count].destinationFloor = destination;
        requestQueue.count++;
        sem_post(&requestQueue.sem);
    }
    pthread_mutex_unlock(&requestQueue.mutex);
}

void *elevatorControl(void *arg) {
    Elevator *elevator = (Elevator *)arg;

    while (1) {
        sem_wait(&requestQueue.sem);
        pthread_mutex_lock(&requestQueue.mutex);
        
        // Process the next request
        if (requestQueue.count > 0) {
            Request request = requestQueue.requests[0];
            for (int i = 1; i < requestQueue.count; i++) {
                requestQueue.requests[i - 1] = requestQueue.requests[i];
            }
            requestQueue.count--;
            
            printf("Elevator %d moving from floor %d to floor %d\n", elevator->id, elevator->currentFloor, request.currentFloor);
            elevator->currentFloor = request.currentFloor;
            sleep(1); // Simulate time taken to reach the floor

            printf("Elevator %d reached floor %d\n", elevator->id, elevator->currentFloor);
            printf("Elevator %d continuing to floor %d\n", elevator->id, request.destinationFloor);
            elevator->currentFloor = request.destinationFloor;
            sleep(1); // Simulate time taken to reach destination

            printf("Elevator %d reached destination floor %d\n", elevator->id, elevator->currentFloor);
        }
        
        pthread_mutex_unlock(&requestQueue.mutex);
    }
}

void requestElevator(int currentFloor, int destinationFloor) {
    addRequest(currentFloor, destinationFloor);
}

int main() {
    initializeRequestQueue();

    pthread_t elevatorThreads[2];

    // Initialize two elevators
    for (int i = 0; i < 2; i++) {
        elevators[i].currentFloor = 0;
        elevators[i].capacity = MAX_CAPACITY;
        elevators[i].id = i + 1;
        pthread_create(&elevatorThreads[i], NULL, elevatorControl, &elevators[i]);
    }

    // Simulated requests
    requestElevator(0, 3);
    sleep(2);
    requestElevator(1, 5);
    sleep(2);
    requestElevator(2, 8);
    sleep(2);
    requestElevator(3, 0);
    sleep(2);
    requestElevator(5, 2);
    sleep(2);
    requestElevator(0, 9);
    
    // Wait for elevator threads to finish
    for (int i = 0; i < 2; i++) {
        pthread_join(elevatorThreads[i], NULL);
    }

    // Cleanup
    sem_destroy(&requestQueue.sem);
    pthread_mutex_destroy(&requestQueue.mutex);

    return 0;
}