//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: protected
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_INTERSECTIONS 4
#define NUM_DIRECTIONS 4

// Semaphores for each intersection and direction
sem_t intersection_sems[NUM_INTERSECTIONS];
sem_t direction_sems[NUM_INTERSECTIONS][NUM_DIRECTIONS];

// Thread function for each intersection
void *intersection_thread(void *arg) {
    int intersection_id = *(int *)arg;

    while (1) {
        // Wait for a car to arrive at the intersection
        sem_wait(&intersection_sems[intersection_id]);

        // Grant access to all cars in the same direction
        for (int i = 0; i < NUM_DIRECTIONS; i++) {
            sem_post(&direction_sems[intersection_id][i]);
        }

        // Wait for all cars to leave the intersection
        for (int i = 0; i < NUM_DIRECTIONS; i++) {
            sem_wait(&direction_sems[intersection_id][i]);
        }
    }

    return NULL;
}

// Thread function for each car
void *car_thread(void *arg) {
    int intersection_id = *(int *)arg;

    while (1) {
        // Drive to the intersection
        // ...

        // Wait for the intersection to become available
        sem_post(&intersection_sems[intersection_id]);
        sem_wait(&direction_sems[intersection_id][0]);

        // Drive through the intersection
        // ...

        // Signal that the car has left the intersection
        sem_post(&direction_sems[intersection_id][0]);
    }

    return NULL;
}

int main() {
    // Initialize semaphores
    for (int i = 0; i < NUM_INTERSECTIONS; i++) {
        sem_init(&intersection_sems[i], 0, 0);
        for (int j = 0; j < NUM_DIRECTIONS; j++) {
            sem_init(&direction_sems[i][j], 0, 0);
        }
    }

    // Create threads for each intersection and car
    pthread_t intersection_threads[NUM_INTERSECTIONS];
    pthread_t car_threads[NUM_INTERSECTIONS * NUM_DIRECTIONS];

    for (int i = 0; i < NUM_INTERSECTIONS; i++) {
        pthread_create(&intersection_threads[i], NULL, intersection_thread, &i);
    }

    for (int i = 0; i < NUM_INTERSECTIONS; i++) {
        for (int j = 0; j < NUM_DIRECTIONS; j++) {
            pthread_create(&car_threads[i * NUM_DIRECTIONS + j], NULL, car_thread, &i);
        }
    }

    // Join all threads
    for (int i = 0; i < NUM_INTERSECTIONS; i++) {
        pthread_join(intersection_threads[i], NULL);
    }

    for (int i = 0; i < NUM_INTERSECTIONS * NUM_DIRECTIONS; i++) {
        pthread_join(car_threads[i], NULL);
    }

    return 0;
}