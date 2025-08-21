//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

// Number of floors
#define FLOORS 10

// Number of elevators
#define ELEVATORS 2

// Maximum number of people in an elevator
#define CAPACITY 5

// Maximum number of people waiting on a floor
#define MAX_WAITING 10

// Semaphores
sem_t mutex;
sem_t waiting[FLOORS];
sem_t elevators[ELEVATORS];

// Shared variables
int elevator_floors[ELEVATORS];
int waiting_count[FLOORS];
int waiting_list[FLOORS][MAX_WAITING];

// Thread functions
void *elevator_thread(void *arg);
void *person_thread(void *arg);

// Main function
int main() {
    // Initialize semaphores
    sem_init(&mutex, 0, 1);
    for (int i = 0; i < FLOORS; i++) {
        sem_init(&waiting[i], 0, 0);
    }
    for (int i = 0; i < ELEVATORS; i++) {
        sem_init(&elevators[i], 0, 0);
    }

    // Initialize shared variables
    for (int i = 0; i < ELEVATORS; i++) {
        elevator_floors[i] = 0;
    }
    for (int i = 0; i < FLOORS; i++) {
        waiting_count[i] = 0;
    }

    // Create elevator threads
    pthread_t elevator_threads[ELEVATORS];
    for (int i = 0; i < ELEVATORS; i++) {
        pthread_create(&elevator_threads[i], NULL, elevator_thread, (void *)i);
    }

    // Create person threads
    pthread_t person_threads[100];
    for (int i = 0; i < 100; i++) {
        pthread_create(&person_threads[i], NULL, person_thread, (void *)i);
    }

    // Join elevator threads
    for (int i = 0; i < ELEVATORS; i++) {
        pthread_join(elevator_threads[i], NULL);
    }

    // Join person threads
    for (int i = 0; i < 100; i++) {
        pthread_join(person_threads[i], NULL);
    }

    // Destroy semaphores
    sem_destroy(&mutex);
    for (int i = 0; i < FLOORS; i++) {
        sem_destroy(&waiting[i]);
    }
    for (int i = 0; i < ELEVATORS; i++) {
        sem_destroy(&elevators[i]);
    }

    return 0;
}

// Elevator thread function
void *elevator_thread(void *arg) {
    int id = (int)arg;

    while (1) {
        // Wait for a floor to be requested
        sem_wait(&elevators[id]);

        // Get the requested floor
        int floor;
        sem_wait(&mutex);
        floor = elevator_floors[id];
        sem_post(&mutex);

        // Move the elevator to the requested floor
        printf("Elevator %d moving to floor %d\n", id, floor);
        elevator_floors[id] = floor;

        // Open the elevator doors
        printf("Elevator %d doors open on floor %d\n", id, floor);

        // Allow people to enter the elevator
        for (int i = 0; i < waiting_count[floor]; i++) {
            sem_post(&waiting[waiting_list[floor][i]]);
        }

        // Close the elevator doors
        printf("Elevator %d doors closed on floor %d\n", id, floor);

        // Move the elevator to the next floor
        int next_floor;
        sem_wait(&mutex);
        if (floor < FLOORS - 1) {
            next_floor = floor + 1;
        } else {
            next_floor = 0;
        }
        sem_post(&mutex);

        printf("Elevator %d moving to floor %d\n", id, next_floor);
        elevator_floors[id] = next_floor;
    }

    return NULL;
}

// Person thread function
void *person_thread(void *arg) {
    int id = (int)arg;

    // Get a random floor to go to
    int floor = rand() % FLOORS;

    // Wait for the elevator to arrive
    sem_wait(&waiting[floor]);

    // Enter the elevator
    printf("Person %d entered elevator on floor %d\n", id, floor);

    // Wait for the elevator to reach the destination floor
    sem_wait(&mutex);
    while (elevator_floors[0] != floor && elevator_floors[1] != floor) {
        sem_post(&mutex);
        sem_wait(&waiting[floor]);
        sem_wait(&mutex);
    }
    sem_post(&mutex);

    // Exit the elevator
    printf("Person %d exited elevator on floor %d\n", id, floor);

    return NULL;
}