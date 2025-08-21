//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 2
#define MAX_PASSENGERS 10

typedef struct {
    int floor;
    int direction; // 1 up , 0 down
    int num_passengers;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} elevator_t;

elevator_t elevators[NUM_ELEVATORS];

void init_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].floor = 0;
        elevators[i].direction = 1;
        elevators[i].num_passengers = 0;
        pthread_mutex_init(&elevators[i].mutex, NULL);
        pthread_cond_init(&elevators[i].cond, NULL);
    }
}

void *elevator_thread(void *arg) {
    int elevator_id = (int) arg;
    while (1) {
        // Wait for a passenger to request the elevator
        pthread_mutex_lock(&elevators[elevator_id].mutex);
        while (elevators[elevator_id].num_passengers == 0) {
            pthread_cond_wait(&elevators[elevator_id].cond, &elevators[elevator_id].mutex);
        }
        pthread_mutex_unlock(&elevators[elevator_id].mutex);

        // Pick up the passengers
        printf("Elevator %d picking up %d passengers on floor %d.\n", elevator_id, elevators[elevator_id].num_passengers, elevators[elevator_id].floor);
        elevators[elevator_id].num_passengers = 0;

        // Decide which direction to go
        if (elevators[elevator_id].direction == 1) {
            // Going up
            for (int i = elevators[elevator_id].floor + 1; i < NUM_FLOORS; i++) {
                // Check if there are any passengers waiting on this floor
                if (elevators[elevator_id].num_passengers > 0) {
                    // Pick up the passengers
                    printf("Elevator %d picking up %d passengers on floor %d.\n", elevator_id, elevators[elevator_id].num_passengers, i);
                    elevators[elevator_id].num_passengers = 0;
                }
            }
            // Reached the top floor
            elevators[elevator_id].direction = 0;
        } else {
            // Going down
            for (int i = elevators[elevator_id].floor - 1; i >= 0; i--) {
                // Check if there are any passengers waiting on this floor
                if (elevators[elevator_id].num_passengers > 0) {
                    // Pick up the passengers
                    printf("Elevator %d picking up %d passengers on floor %d.\n", elevator_id, elevators[elevator_id].num_passengers, i);
                    elevators[elevator_id].num_passengers = 0;
                }
            }
            // Reached the bottom floor
            elevators[elevator_id].direction = 1;
        }
    }
}

int main() {
    init_elevators();

    // Create the elevator threads
    pthread_t elevator_threads[NUM_ELEVATORS];
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_create(&elevator_threads[i], NULL, elevator_thread, (void *) i);
    }

    // Simulate passengers requesting the elevator
    while (1) {
        // Generate a random floor and direction
        int floor = rand() % NUM_FLOORS;
        int direction = rand() % 2;

        // Find an elevator that is going in the desired direction
        int elevator_id = -1;
        for (int i = 0; i < NUM_ELEVATORS; i++) {
            if (elevators[i].direction == direction) {
                elevator_id = i;
                break;
            }
        }

        // If no elevator is going in the desired direction, choose the closest elevator
        if (elevator_id == -1) {
            int min_distance = NUM_FLOORS;
            for (int i = 0; i < NUM_ELEVATORS; i++) {
                int distance = abs(elevators[i].floor - floor);
                if (distance < min_distance) {
                    min_distance = distance;
                    elevator_id = i;
                }
            }
        }

        // Request the elevator
        pthread_mutex_lock(&elevators[elevator_id].mutex);
        elevators[elevator_id].num_passengers++;
        pthread_cond_signal(&elevators[elevator_id].cond);
        pthread_mutex_unlock(&elevators[elevator_id].mutex);
    }

    // Destroy the elevator threads
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_join(elevator_threads[i], NULL);
    }

    return 0;
}