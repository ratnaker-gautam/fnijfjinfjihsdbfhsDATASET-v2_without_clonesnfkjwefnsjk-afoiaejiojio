//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define FLOORS 10
#define MAX_CAPACITY 5

typedef struct {
    int current_floor;
    int direction; // 1 for up, -1 for down
    int passengers;
} Elevator;

sem_t mutex; // Semaphore for thread safety
sem_t empty; // Semaphore for elevator capacity
sem_t full; // Semaphore for occupied capacity

Elevator elevator = {0, 1, 0}; // Start on ground floor, moving up, 0 passengers

void* elevator_run(void* arg) {
    while (1) {
        // Move elevator to next floor
        if (elevator.direction == 1) {
            elevator.current_floor++;
            if (elevator.current_floor == FLOORS - 1) {
                elevator.direction = -1; // Change direction
            }
        } else {
            elevator.current_floor--;
            if (elevator.current_floor == 0) {
                elevator.direction = 1; // Change direction
            }
        }
        printf("Elevator at floor %d, direction: %s, passengers: %d\n",
               elevator.current_floor,
               (elevator.direction == 1) ? "UP" : "DOWN",
               elevator.passengers);
        sleep(1); // Simulate time taken to move
    }
    return NULL;
}

void* passenger_entry(void* arg) {
    int id = *((int *)arg);

    while (1) {
        int requested_floor = rand() % FLOORS; // Random floor requested
        printf("Passenger %d requesting floor %d\n", id, requested_floor);
        
        sem_wait(&empty); // Wait for elevator capacity
        sem_wait(&mutex); // Enter critical section

        elevator.passengers++;
        printf("Passenger %d entered elevator on floor %d. Total passengers: %d\n", 
               id, elevator.current_floor, elevator.passengers);
        
        sem_post(&mutex); // Exit critical section
        sem_post(&full); // Notify that there is one more passenger

        // Simulate time passing during ride
        sleep(rand() % 3 + 1); // Ride for a random time

        sem_wait(&mutex); // Enter critical section

        elevator.passengers--;
        printf("Passenger %d exited elevator at floor %d. Total passengers: %d\n", 
               id, requested_floor, elevator.passengers);
        
        sem_post(&mutex); // Exit critical section
        sem_post(&empty); // Notify that there is one less passenger

        sleep(rand() % 5); // Wait before requesting another ride
    }
    return NULL;
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    
    // Initialize semaphores
    sem_init(&mutex, 0, 1);
    sem_init(&empty, 0, MAX_CAPACITY);
    sem_init(&full, 0, 0);
    
    pthread_t elevator_thread;
    pthread_t passengers[10]; // Create 10 passenger threads
    int passenger_ids[10];

    pthread_create(&elevator_thread, NULL, elevator_run, NULL);

    for(int i = 0; i < 10; i++) {
        passenger_ids[i] = i + 1; // IDs from 1 to 10
        pthread_create(&passengers[i], NULL, passenger_entry, &passenger_ids[i]);
    }

    // Join threads (although in this example, they run indefinitely)
    pthread_join(elevator_thread, NULL);
    for (int i = 0; i < 10; i++) {
        pthread_join(passengers[i], NULL);
    }

    // Destroy semaphores
    sem_destroy(&mutex);
    sem_destroy(&empty);
    sem_destroy(&full);

    return 0;
}