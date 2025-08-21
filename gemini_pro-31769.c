//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

// Shared variables
int current_phase = 1;
int car_count = 0;
int pedestrian_count = 0;

// Semaphores
sem_t car_sem;
sem_t pedestrian_sem;
sem_t mutex;

// Thread functions
void *car_thread(void *arg) {
    // Acquire the car semaphore
    sem_wait(&car_sem);

    // Enter the critical section
    sem_wait(&mutex);

    // Update shared variables
    car_count++;

    // Leave the critical section
    sem_post(&mutex);

    // Wait for the green light
    while (current_phase != 1) {
        // Sleep for a random amount of time
        usleep(rand() % 100000);
    }

    // Cross the intersection
    sleep(1);

    // Exit the critical section
    sem_wait(&mutex);

    // Update shared variables
    car_count--;

    // Leave the critical section
    sem_post(&mutex);

    // Release the car semaphore
    sem_post(&car_sem);

    return NULL;
}

void *pedestrian_thread(void *arg) {
    // Acquire the pedestrian semaphore
    sem_wait(&pedestrian_sem);

    // Enter the critical section
    sem_wait(&mutex);

    // Update shared variables
    pedestrian_count++;

    // Leave the critical section
    sem_post(&mutex);

    // Wait for the green light
    while (current_phase != 2) {
        // Sleep for a random amount of time
        usleep(rand() % 100000);
    }

    // Cross the intersection
    sleep(1);

    // Exit the critical section
    sem_wait(&mutex);

    // Update shared variables
    pedestrian_count--;

    // Leave the critical section
    sem_post(&mutex);

    // Release the pedestrian semaphore
    sem_post(&pedestrian_sem);

    return NULL;
}

// Main function
int main() {
    // Initialize semaphores
    sem_init(&car_sem, 0, 1);
    sem_init(&pedestrian_sem, 0, 1);
    sem_init(&mutex, 0, 1);

    // Create threads
    pthread_t car_threads[10];
    pthread_t pedestrian_threads[10];
    for (int i = 0; i < 10; i++) {
        pthread_create(&car_threads[i], NULL, car_thread, NULL);
        pthread_create(&pedestrian_threads[i], NULL, pedestrian_thread, NULL);
    }

    // Join threads
    for (int i = 0; i < 10; i++) {
        pthread_join(car_threads[i], NULL);
        pthread_join(pedestrian_threads[i], NULL);
    }

    // Destroy semaphores
    sem_destroy(&car_sem);
    sem_destroy(&pedestrian_sem);
    sem_destroy(&mutex);

    return 0;
}