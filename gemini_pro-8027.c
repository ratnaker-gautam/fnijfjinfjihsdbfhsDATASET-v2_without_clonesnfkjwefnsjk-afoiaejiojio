//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include <semaphore.h>

// Traffic light states
#define RED 0
#define YELLOW 1
#define GREEN 2

// Semaphores to control access to the traffic light
sem_t red_sem;
sem_t yellow_sem;
sem_t green_sem;

// Function to simulate a traffic light
void *traffic_light(void *arg) {
    int state = RED;
    while (true) {
        switch (state) {
            case RED:
                printf("Red light on\n");
                sem_post(&red_sem);
                sem_wait(&yellow_sem);
                state = YELLOW;
                break;
            case YELLOW:
                printf("Yellow light on\n");
                sem_post(&yellow_sem);
                sem_wait(&green_sem);
                state = GREEN;
                break;
            case GREEN:
                printf("Green light on\n");
                sem_post(&green_sem);
                sem_wait(&red_sem);
                state = RED;
                break;
        }
    }
    return NULL;
}

// Function to simulate a car
void *car(void *arg) {
    while (true) {
        // Wait for the green light
        sem_wait(&green_sem);

        // Drive through the intersection
        printf("Car driving through the intersection\n");

        // Wait for the red light
        sem_wait(&red_sem);
    }
    return NULL;
}

int main() {
    // Initialize the semaphores
    sem_init(&red_sem, 0, 1);
    sem_init(&yellow_sem, 0, 0);
    sem_init(&green_sem, 0, 0);

    // Create the traffic light thread
    pthread_t traffic_light_thread;
    pthread_create(&traffic_light_thread, NULL, traffic_light, NULL);

    // Create the car threads
    pthread_t car_threads[10];
    for (int i = 0; i < 10; i++) {
        pthread_create(&car_threads[i], NULL, car, NULL);
    }

    // Join the threads
    pthread_join(traffic_light_thread, NULL);
    for (int i = 0; i < 10; i++) {
        pthread_join(car_threads[i], NULL);
    }

    // Destroy the semaphores
    sem_destroy(&red_sem);
    sem_destroy(&yellow_sem);
    sem_destroy(&green_sem);

    return 0;
}