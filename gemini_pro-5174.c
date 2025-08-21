//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 2

// Elevator states
#define ELEVATOR_IDLE 0
#define ELEVATOR_MOVING 1
#define ELEVATOR_DOOR_OPEN 2

// Passenger states
#define PASSENGER_WAITING 0
#define PASSENGER_IN_ELEVATOR 1

// Semaphores
sem_t elevator_sems[NUM_ELEVATORS];
sem_t passenger_sems[NUM_FLOORS];

// Mutexes
pthread_mutex_t elevator_mutexes[NUM_ELEVATORS];
pthread_mutex_t passenger_mutexes[NUM_FLOORS];

// Elevator data structures
typedef struct {
    int state;
    int current_floor;
    int destination_floor;
    pthread_t thread;
} elevator_t;

elevator_t elevators[NUM_ELEVATORS];

// Passenger data structures
typedef struct {
    int state;
    int current_floor;
    int destination_floor;
    pthread_t thread;
} passenger_t;

passenger_t passengers[NUM_FLOORS];

// Elevator thread function
void *elevator_thread(void *arg) {
    elevator_t *elevator = (elevator_t *)arg;

    while (1) {
        // Wait for a passenger to enter the elevator
        sem_wait(&elevator_sems[elevator - elevators]);

        // Lock the elevator mutex
        pthread_mutex_lock(&elevator_mutexes[elevator - elevators]);

        // Set the elevator state to moving
        elevator->state = ELEVATOR_MOVING;

        // Unlock the elevator mutex
        pthread_mutex_unlock(&elevator_mutexes[elevator - elevators]);

        // Move the elevator to the passenger's floor
        elevator->current_floor = elevator->destination_floor;

        // Wait for the passenger to exit the elevator
        sem_wait(&elevator_sems[elevator - elevators]);

        // Lock the elevator mutex
        pthread_mutex_lock(&elevator_mutexes[elevator - elevators]);

        // Set the elevator state to idle
        elevator->state = ELEVATOR_IDLE;

        // Unlock the elevator mutex
        pthread_mutex_unlock(&elevator_mutexes[elevator - elevators]);
    }

    return NULL;
}

// Passenger thread function
void *passenger_thread(void *arg) {
    passenger_t *passenger = (passenger_t *)arg;

    while (1) {
        // Wait for the elevator to arrive at the passenger's floor
        sem_wait(&passenger_sems[passenger - passengers]);

        // Lock the passenger mutex
        pthread_mutex_lock(&passenger_mutexes[passenger - passengers]);

        // Set the passenger state to in elevator
        passenger->state = PASSENGER_IN_ELEVATOR;

        // Unlock the passenger mutex
        pthread_mutex_unlock(&passenger_mutexes[passenger - passengers]);

        // Wait for the elevator to reach the passenger's destination floor
        sem_wait(&passenger_sems[passenger - passengers]);

        // Lock the passenger mutex
        pthread_mutex_lock(&passenger_mutexes[passenger - passengers]);

        // Set the passenger state to waiting
        passenger->state = PASSENGER_WAITING;

        // Unlock the passenger mutex
        pthread_mutex_unlock(&passenger_mutexes[passenger - passengers]);
    }

    return NULL;
}

// Main function
int main() {
    // Initialize the semaphores and mutexes
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        sem_init(&elevator_sems[i], 0, 0);
        pthread_mutex_init(&elevator_mutexes[i], NULL);
    }

    for (int i = 0; i < NUM_FLOORS; i++) {
        sem_init(&passenger_sems[i], 0, 0);
        pthread_mutex_init(&passenger_mutexes[i], NULL);
    }

    // Create the elevator threads
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].state = ELEVATOR_IDLE;
        elevators[i].current_floor = 0;
        elevators[i].destination_floor = 0;
        pthread_create(&elevators[i].thread, NULL, elevator_thread, &elevators[i]);
    }

    // Create the passenger threads
    for (int i = 0; i < NUM_FLOORS; i++) {
        passengers[i].state = PASSENGER_WAITING;
        passengers[i].current_floor = i;
        passengers[i].destination_floor = (i + 1) % NUM_FLOORS;
        pthread_create(&passengers[i].thread, NULL, passenger_thread, &passengers[i]);
    }

    // Join the threads
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_join(elevators[i].thread, NULL);
    }

    for (int i = 0; i < NUM_FLOORS; i++) {
        pthread_join(passengers[i].thread, NULL);
    }

    // Destroy the semaphores and mutexes
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        sem_destroy(&elevator_sems[i]);
        pthread_mutex_destroy(&elevator_mutexes[i]);
    }

    for (int i = 0; i < NUM_FLOORS; i++) {
        sem_destroy(&passenger_sems[i]);
        pthread_mutex_destroy(&passenger_mutexes[i]);
    }

    return 0;
}