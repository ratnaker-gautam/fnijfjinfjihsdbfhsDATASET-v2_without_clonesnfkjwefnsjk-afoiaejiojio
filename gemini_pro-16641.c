//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 2
#define MAX_PASSENGERS 5

#define SEM_FLOOR_UP_BASE "SEM_FLOOR_UP_"
#define SEM_FLOOR_DOWN_BASE "SEM_FLOOR_DOWN_"
#define SEM_ELEVATOR_BASE "SEM_ELEVATOR_"

sem_t sem_floor_up[NUM_FLOORS];
sem_t sem_floor_down[NUM_FLOORS];
sem_t sem_elevator[NUM_ELEVATORS];

int elevator_position[NUM_ELEVATORS];

void *elevator_thread(void *arg) {
    int elevator_id = *(int *)arg;
    while (1) {
        // Wait for a passenger to call the elevator
        sem_wait(&sem_floor_up[elevator_position[elevator_id]]);
        sem_wait(&sem_floor_down[elevator_position[elevator_id]]);

        // Move the elevator to the requested floor
        int target_floor = rand() % NUM_FLOORS;
        while (target_floor == elevator_position[elevator_id]) {
            target_floor = rand() % NUM_FLOORS;
        }
        if (target_floor > elevator_position[elevator_id]) {
            for (int i = elevator_position[elevator_id] + 1; i <= target_floor; i++) {
                sem_post(&sem_elevator[i]);
            }
        } else {
            for (int i = elevator_position[elevator_id] - 1; i >= target_floor; i--) {
                sem_post(&sem_elevator[i]);
            }
        }
        elevator_position[elevator_id] = target_floor;

        // Open the elevator doors
        sem_post(&sem_elevator[elevator_position[elevator_id]]);

        // Wait for the passengers to get on and off the elevator
        sleep(1);

        // Close the elevator doors
        sem_wait(&sem_elevator[elevator_position[elevator_id]]);
    }
}

void *passenger_thread(void *arg) {
    int passenger_id = *(int *)arg;
    while (1) {
        // Choose a random floor to go to
        int target_floor = rand() % NUM_FLOORS;

        // Call the elevator
        if (target_floor > passenger_id) {
            sem_post(&sem_floor_up[passenger_id]);
        } else {
            sem_post(&sem_floor_down[passenger_id]);
        }

        // Wait for the elevator to arrive
        sem_wait(&sem_elevator[passenger_id]);

        // Get on the elevator
        printf("Passenger %d got on the elevator at floor %d.\n", passenger_id, passenger_id);

        // Wait for the elevator to reach the target floor
        sem_wait(&sem_elevator[target_floor]);

        // Get off the elevator
        printf("Passenger %d got off the elevator at floor %d.\n", passenger_id, target_floor);
    }
}

int main() {
    // Initialize the semaphores
    for (int i = 0; i < NUM_FLOORS; i++) {
        sem_init(&sem_floor_up[i], 0, 0);
        sem_init(&sem_floor_down[i], 0, 0);
    }
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        sem_init(&sem_elevator[i], 0, 0);
    }

    // Create the elevator threads
    pthread_t elevator_threads[NUM_ELEVATORS];
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        int *elevator_id = malloc(sizeof(int));
        *elevator_id = i;
        pthread_create(&elevator_threads[i], NULL, elevator_thread, (void *)elevator_id);
    }

    // Create the passenger threads
    pthread_t passenger_threads[MAX_PASSENGERS];
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        int *passenger_id = malloc(sizeof(int));
        *passenger_id = i;
        pthread_create(&passenger_threads[i], NULL, passenger_thread, (void *)passenger_id);
    }

    // Join the threads
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_join(elevator_threads[i], NULL);
    }
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        pthread_join(passenger_threads[i], NULL);
    }

    // Destroy the semaphores
    for (int i = 0; i < NUM_FLOORS; i++) {
        sem_destroy(&sem_floor_up[i]);
        sem_destroy(&sem_floor_down[i]);
    }
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        sem_destroy(&sem_elevator[i]);
    }

    return 0;
}