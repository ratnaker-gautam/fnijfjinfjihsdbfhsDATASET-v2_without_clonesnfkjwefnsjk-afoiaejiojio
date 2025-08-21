//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_CARS 100
#define NUM_LANES 3

// Semaphore to protect the shared resource - lanes
sem_t lanes_sem;

// Mutex to protect the shared resource - cars
pthread_mutex_t cars_mutex;

// Condition variable to wait for all cars to finish their journey
pthread_cond_t all_cars_finished;

// Structure to represent a car
typedef struct {
    int id;
    int lane;
    int speed;
} car_t;

// Array of cars
car_t cars[NUM_CARS];

// Function to initialize the cars
void init_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i;
        cars[i].lane = rand() % NUM_LANES;
        cars[i].speed = rand() % 10 + 1;
    }
}

// Function to simulate the movement of a car
void *move_car(void *arg) {
    car_t *car = (car_t *)arg;

    // Acquire the lanes semaphore
    sem_wait(&lanes_sem);
    
    // Lock the cars mutex
    pthread_mutex_lock(&cars_mutex);

    // Update the car's position
    car->lane += car->speed;

    // Unlock the cars mutex
    pthread_mutex_unlock(&cars_mutex);

    // Release the lanes semaphore
    sem_post(&lanes_sem);

    // Check if all cars have finished their journey
    pthread_mutex_lock(&cars_mutex);
    int all_cars_finished_flag = 1;
    for (int i = 0; i < NUM_CARS; i++) {
        if (cars[i].lane < NUM_LANES) {
            all_cars_finished_flag = 0;
            break;
        }
    }
    pthread_mutex_unlock(&cars_mutex);

    // If all cars have finished their journey, signal the all_cars_finished condition variable
    if (all_cars_finished_flag) {
        pthread_cond_signal(&all_cars_finished);
    }

    return NULL;
}

// Main function
int main() {
    // Initialize the cars
    init_cars();

    // Initialize the semaphores and mutexes
    sem_init(&lanes_sem, 0, NUM_LANES);
    pthread_mutex_init(&cars_mutex, NULL);
    pthread_cond_init(&all_cars_finished, NULL);

    // Create threads for each car
    pthread_t car_threads[NUM_CARS];
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_create(&car_threads[i], NULL, move_car, &cars[i]);
    }

    // Wait for all cars to finish their journey
    pthread_cond_wait(&all_cars_finished, &cars_mutex);

    // Join the threads
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(car_threads[i], NULL);
    }

    // Destroy the semaphores and mutexes
    sem_destroy(&lanes_sem);
    pthread_mutex_destroy(&cars_mutex);
    pthread_cond_destroy(&all_cars_finished);

    return 0;
}