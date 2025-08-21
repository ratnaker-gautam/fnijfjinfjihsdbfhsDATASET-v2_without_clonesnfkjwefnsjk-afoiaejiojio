//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include <semaphore.h>

// Define the traffic light colors
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the number of traffic lights
#define NUM_LIGHTS 3

// Define the time (in seconds) that each light stays on
#define LIGHT_TIME 5

// Create a semaphore for each traffic light
sem_t light_semaphores[NUM_LIGHTS];

// Create a thread for each traffic light
pthread_t light_threads[NUM_LIGHTS];

// Function to run the traffic light
void* run_light(void* arg) {
    // Get the light number
    int light_number = (int)arg;

    // Loop forever, changing the light color every LIGHT_TIME seconds
    while (true) {
        // Change the light color
        sem_wait(&light_semaphores[light_number]);
        switch (light_number) {
            case RED:
                printf("Light %d is RED\n", light_number);
                break;
            case YELLOW:
                printf("Light %d is YELLOW\n", light_number);
                break;
            case GREEN:
                printf("Light %d is GREEN\n", light_number);
                break;
        }
        sem_post(&light_semaphores[light_number]);

        // Wait for LIGHT_TIME seconds
        sleep(LIGHT_TIME);
    }

    return NULL;
}

// Main function
int main() {
    // Initialize the semaphores
    for (int i = 0; i < NUM_LIGHTS; i++) {
        sem_init(&light_semaphores[i], 0, 1);
    }

    // Create the threads
    for (int i = 0; i < NUM_LIGHTS; i++) {
        pthread_create(&light_threads[i], NULL, run_light, (void*)i);
    }

    // Join the threads
    for (int i = 0; i < NUM_LIGHTS; i++) {
        pthread_join(light_threads[i], NULL);
    }

    // Destroy the semaphores
    for (int i = 0; i < NUM_LIGHTS; i++) {
        sem_destroy(&light_semaphores[i]);
    }

    return 0;
}