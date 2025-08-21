//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

// Define the traffic light colors
#define RED 0
#define YELLOW 1
#define GREEN 2

// Declare the semaphores
sem_t green_light;
sem_t yellow_light;
sem_t red_light;

// Declare the mutex
pthread_mutex_t lock;

// Define the thread functions
void *green_light_thread(void *arg);
void *yellow_light_thread(void *arg);
void *red_light_thread(void *arg);

// Main function
int main() {
    // Initialize the semaphores
    sem_init(&green_light, 0, 1);
    sem_init(&yellow_light, 0, 0);
    sem_init(&red_light, 0, 0);

    // Initialize the mutex
    pthread_mutex_init(&lock, NULL);

    // Create the threads
    pthread_t green_light_thread_id;
    pthread_t yellow_light_thread_id;
    pthread_t red_light_thread_id;
    pthread_create(&green_light_thread_id, NULL, green_light_thread, NULL);
    pthread_create(&yellow_light_thread_id, NULL, yellow_light_thread, NULL);
    pthread_create(&red_light_thread_id, NULL, red_light_thread, NULL);

    // Wait for the threads to finish
    pthread_join(green_light_thread_id, NULL);
    pthread_join(yellow_light_thread_id, NULL);
    pthread_join(red_light_thread_id, NULL);

    // Destroy the semaphores
    sem_destroy(&green_light);
    sem_destroy(&yellow_light);
    sem_destroy(&red_light);

    // Destroy the mutex
    pthread_mutex_destroy(&lock);

    return 0;
}

// Green light thread function
void *green_light_thread(void *arg) {
    while (1) {
        // Acquire the mutex
        pthread_mutex_lock(&lock);

        // Wait for the green light semaphore
        sem_wait(&green_light);

        // Turn on the green light
        printf("Green light on\n");

        // Release the mutex
        pthread_mutex_unlock(&lock);

        // Sleep for 10 seconds
        sleep(10);

        // Acquire the mutex
        pthread_mutex_lock(&lock);

        // Turn off the green light
        printf("Green light off\n");

        // Post the yellow light semaphore
        sem_post(&yellow_light);

        // Release the mutex
        pthread_mutex_unlock(&lock);
    }
}

// Yellow light thread function
void *yellow_light_thread(void *arg) {
    while (1) {
        // Acquire the mutex
        pthread_mutex_lock(&lock);

        // Wait for the yellow light semaphore
        sem_wait(&yellow_light);

        // Turn on the yellow light
        printf("Yellow light on\n");

        // Release the mutex
        pthread_mutex_unlock(&lock);

        // Sleep for 5 seconds
        sleep(5);

        // Acquire the mutex
        pthread_mutex_lock(&lock);

        // Turn off the yellow light
        printf("Yellow light off\n");

        // Post the red light semaphore
        sem_post(&red_light);

        // Release the mutex
        pthread_mutex_unlock(&lock);
    }
}

// Red light thread function
void *red_light_thread(void *arg) {
    while (1) {
        // Acquire the mutex
        pthread_mutex_lock(&lock);

        // Wait for the red light semaphore
        sem_wait(&red_light);

        // Turn on the red light
        printf("Red light on\n");

        // Release the mutex
        pthread_mutex_unlock(&lock);

        // Sleep for 15 seconds
        sleep(15);

        // Acquire the mutex
        pthread_mutex_lock(&lock);

        // Turn off the red light
        printf("Red light off\n");

        // Post the green light semaphore
        sem_post(&green_light);

        // Release the mutex
        pthread_mutex_unlock(&lock);
    }
}