//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define FLOORS 5
#define ELEVATORS 2

typedef struct {
    int currentFloor;
    int destinationFloor;
    int id;
} Elevator;

Elevator elevators[ELEVATORS];
sem_t sem;

void* elevator_thread(void* arg) {
    Elevator* e = (Elevator*)arg;
    while(1) {
        sem_wait(&sem); // Request access to shared resource
        if (e->currentFloor < e->destinationFloor) {
            printf("Elevator %d moving UP from floor %d to %d\n", e->id, e->currentFloor, e->destinationFloor);
            e->currentFloor++;
        } else if (e->currentFloor > e->destinationFloor) {
            printf("Elevator %d moving DOWN from floor %d to %d\n", e->id, e->currentFloor, e->destinationFloor);
            e->currentFloor--;
        } else {
            printf("Elevator %d reached destination floor %d\n", e->id, e->currentFloor);
            e->destinationFloor = -1; // Reset destination after arrival
        }
        sem_post(&sem); // Release access to shared resource
        sleep(1); // Simulate time taken for travel
    }
    return NULL;
}

void request_elevator(int floor, int targetFloor) {
    int minIndex = -1;
    int minDistance = FLOORS;

    for (int i = 0; i < ELEVATORS; i++) {
        if (abs(elevators[i].currentFloor - floor) < minDistance) {
            minDistance = abs(elevators[i].currentFloor - floor);
            minIndex = i;
        }
    }

    if (minIndex != -1) {
        elevators[minIndex].destinationFloor = targetFloor;
        printf("Elevator %d assigned to request from floor %d to %d\n", elevators[minIndex].id, floor, targetFloor);
    }
}

void init_elevators() {
    for (int i = 0; i < ELEVATORS; i++) {
        elevators[i].currentFloor = 0; // Start at ground floor
        elevators[i].destinationFloor = -1; // No destination initially
        elevators[i].id = i;
    }
}

int main() {
    init_elevators();
    pthread_t elevatorThreads[ELEVATORS];
    sem_init(&sem, 0, 1); // Initialize the semaphore

    for (int i = 0; i < ELEVATORS; i++) {
        pthread_create(&elevatorThreads[i], NULL, elevator_thread, (void*)&elevators[i]);
    }
    
    // Simulate elevator requests
    request_elevator(0, 3);
    sleep(10); // Let it operate for a while
    request_elevator(2, 0);
    sleep(10); // Let it operate for a while
    request_elevator(4, 1);
    sleep(10); // Let it operate for a while

    // Clean up and finish
    sem_destroy(&sem);
    for (int i = 0; i < ELEVATORS; i++) {
        pthread_cancel(elevatorThreads[i]); // Stop the threads
        pthread_join(elevatorThreads[i], NULL);
    }

    return 0;
}