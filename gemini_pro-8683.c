//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_INTERSECTIONS 4
#define NUM_CARS 100

typedef struct {
    int id;
    int intersection_id;
    bool is_waiting;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} car_t;

typedef struct {
    int id;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} intersection_t;

car_t cars[NUM_CARS];
intersection_t intersections[NUM_INTERSECTIONS];

void *car_thread(void *arg) {
    car_t *car = (car_t *)arg;

    // Drive to the intersection
    printf("Car %d driving to intersection %d\n", car->id, car->intersection_id);
    sleep(rand() % 10);

    // Lock the intersection mutex
    pthread_mutex_lock(&intersections[car->intersection_id].mutex);

    // Wait for the intersection to be clear
    while (car->is_waiting) {
        pthread_cond_wait(&intersections[car->intersection_id].cond, &intersections[car->intersection_id].mutex);
    }

    // Enter the intersection
    printf("Car %d entering intersection %d\n", car->id, car->intersection_id);

    // Sleep for a random amount of time
    sleep(rand() % 10);

    // Leave the intersection
    printf("Car %d leaving intersection %d\n", car->id, car->intersection_id);

    // Unlock the intersection mutex
    pthread_mutex_unlock(&intersections[car->intersection_id].mutex);

    return NULL;
}

void *intersection_thread(void *arg) {
    intersection_t *intersection = (intersection_t *)arg;

    while (true) {
        // Lock the intersection mutex
        pthread_mutex_lock(&intersection->mutex);

        // Wait for a car to arrive
        pthread_cond_wait(&intersection->cond, &intersection->mutex);

        // Check if all cars are waiting
        bool all_waiting = true;
        for (int i = 0; i < NUM_CARS; i++) {
            if (!cars[i].is_waiting) {
                all_waiting = false;
                break;
            }
        }

        // If all cars are waiting, allow them to proceed
        if (all_waiting) {
            for (int i = 0; i < NUM_CARS; i++) {
                cars[i].is_waiting = false;
                pthread_cond_signal(&cars[i].cond);
            }
        }

        // Unlock the intersection mutex
        pthread_mutex_unlock(&intersection->mutex);
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    // Initialize the cars
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i;
        cars[i].intersection_id = rand() % NUM_INTERSECTIONS;
        cars[i].is_waiting = false;
        pthread_mutex_init(&cars[i].mutex, NULL);
        pthread_cond_init(&cars[i].cond, NULL);
    }

    // Initialize the intersections
    for (int i = 0; i < NUM_INTERSECTIONS; i++) {
        intersections[i].id = i;
        pthread_mutex_init(&intersections[i].mutex, NULL);
        pthread_cond_init(&intersections[i].cond, NULL);
    }

    // Create the car and intersection threads
    pthread_t car_threads[NUM_CARS];
    pthread_t intersection_threads[NUM_INTERSECTIONS];
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_create(&car_threads[i], NULL, car_thread, &cars[i]);
    }
    for (int i = 0; i < NUM_INTERSECTIONS; i++) {
        pthread_create(&intersection_threads[i], NULL, intersection_thread, &intersections[i]);
    }

    // Join the car and intersection threads
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(car_threads[i], NULL);
    }
    for (int i = 0; i < NUM_INTERSECTIONS; i++) {
        pthread_join(intersection_threads[i], NULL);
    }

    return 0;
}