//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

// Traffic light states
#define RED 0
#define YELLOW 1
#define GREEN 2

// Shared variables
int light_state = RED;  // Initial state of the traffic light
sem_t mutex;            // Mutex to protect the shared variable

// Function to simulate the traffic light controller
void *traffic_light_controller(void *arg) {
    while (1) {
        // Acquire the mutex
        sem_wait(&mutex);

        // Change the traffic light state
        switch (light_state) {
            case RED:
                light_state = GREEN;
                printf("Green light is ON\n");
                break;
            case GREEN:
                light_state = YELLOW;
                printf("Yellow light is ON\n");
                break;
            case YELLOW:
                light_state = RED;
                printf("Red light is ON\n");
                break;
        }

        // Release the mutex
        sem_post(&mutex);

        // Sleep for 2 seconds
        sleep(2);
    }

    return NULL;
}

// Function to simulate a car
void *car(void *arg) {
    while (1) {
        // Acquire the mutex
        sem_wait(&mutex);

        // Check the traffic light state
        if (light_state == GREEN) {
            printf("Car is passing through the intersection\n");
        } else {
            printf("Car is waiting at the intersection\n");
        }

        // Release the mutex
        sem_post(&mutex);

        // Sleep for 1 second
        sleep(1);
    }

    return NULL;
}

int main() {
    // Initialize the mutex
    sem_init(&mutex, 0, 1);

    // Create the traffic light controller thread
    pthread_t controller_thread;
    pthread_create(&controller_thread, NULL, traffic_light_controller, NULL);

    // Create 10 car threads
    pthread_t car_threads[10];
    for (int i = 0; i < 10; i++) {
        pthread_create(&car_threads[i], NULL, car, NULL);
    }

    // Join the threads
    pthread_join(controller_thread, NULL);
    for (int i = 0; i < 10; i++) {
        pthread_join(car_threads[i], NULL);
    }

    // Destroy the mutex
    sem_destroy(&mutex);

    return 0;
}