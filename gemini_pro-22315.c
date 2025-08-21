//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: Cryptic
#include<stdio.h>
#include<stdlib.h>
#include<pthread.h>
#include<semaphore.h>

// Elevator struct
typedef struct Elevator {
    int floor;
    int direction;
    int passengers;
    sem_t mutex;
    sem_t full;
    sem_t empty;
} Elevator;

// Elevator array
Elevator elevators[5];

// Passenger struct
typedef struct Passenger {
    int floor;
    int destination;
    sem_t mutex;
    sem_t boarded;
} Passenger;

// Passenger array
Passenger passengers[10];

// Initialize elevators
void init_elevators() {
    for (int i = 0; i < 5; i++) {
        elevators[i].floor = 0;
        elevators[i].direction = 1;
        elevators[i].passengers = 0;
        sem_init(&elevators[i].mutex, 0, 1);
        sem_init(&elevators[i].full, 0, 0);
        sem_init(&elevators[i].empty, 0, 1);
    }
}

// Initialize passengers
void init_passengers() {
    for (int i = 0; i < 10; i++) {
        passengers[i].floor = rand() % 10;
        passengers[i].destination = rand() % 10;
        sem_init(&passengers[i].mutex, 0, 1);
        sem_init(&passengers[i].boarded, 0, 0);
    }
}

// Elevator thread function
void *elevator_thread(void *arg) {
    Elevator *elevator = (Elevator *)arg;
    while (1) {
        // Wait for elevator to be empty
        sem_wait(&elevator->empty);
        // Acquire elevator mutex
        sem_wait(&elevator->mutex);
        // Load passengers
        for (int i = 0; i < 10; i++) {
            if (passengers[i].floor == elevator->floor && passengers[i].destination == elevator->direction) {
                elevator->passengers++;
                sem_post(&passengers[i].boarded);
            }
        }
        // Release elevator mutex
        sem_post(&elevator->mutex);
        // Signal elevator is full
        sem_post(&elevator->full);
        // Move elevator
        if (elevator->direction == 1) {
            elevator->floor++;
            if (elevator->floor == 10) {
                elevator->direction = -1;
            }
        } else {
            elevator->floor--;
            if (elevator->floor == 0) {
                elevator->direction = 1;
            }
        }
        // Unload passengers
        // Acquire elevator mutex
        sem_wait(&elevator->mutex);
        for (int i = 0; i < 10; i++) {
            if (passengers[i].destination == elevator->floor) {
                elevator->passengers--;
            }
        }
        // Release elevator mutex
        sem_post(&elevator->mutex);
        // Signal elevator is empty
        sem_post(&elevator->empty);
    }
}

// Passenger thread function
void *passenger_thread(void *arg) {
    Passenger *passenger = (Passenger *)arg;
    // Wait for elevator to arrive
    sem_wait(&passenger->boarded);
    // Board elevator
    // Acquire elevator mutex
    sem_wait(&elevators[passenger->floor].mutex);
    // Enter elevator
    elevators[passenger->floor].passengers++;
    // Release elevator mutex
    sem_post(&elevators[passenger->floor].mutex);
    // Wait for elevator to reach destination
    sem_wait(&passenger->boarded);
    // Exit elevator
    // Acquire elevator mutex
    sem_wait(&elevators[passenger->destination].mutex);
    // Leave elevator
    elevators[passenger->destination].passengers--;
    // Release elevator mutex
    sem_post(&elevators[passenger->destination].mutex);
}

int main() {
    // Initialize random seed
    srand(time(NULL));
    // Initialize elevators
    init_elevators();
    // Initialize passengers
    init_passengers();
    // Create elevator threads
    pthread_t elevator_threads[5];
    for (int i = 0; i < 5; i++) {
        pthread_create(&elevator_threads[i], NULL, elevator_thread, &elevators[i]);
    }
    // Create passenger threads
    pthread_t passenger_threads[10];
    for (int i = 0; i < 10; i++) {
        pthread_create(&passenger_threads[i], NULL, passenger_thread, &passengers[i]);
    }
    // Join elevator threads
    for (int i = 0; i < 5; i++) {
        pthread_join(elevator_threads[i], NULL);
    }
    // Join passenger threads
    for (int i = 0; i < 10; i++) {
        pthread_join(passenger_threads[i], NULL);
    }
    return 0;
}