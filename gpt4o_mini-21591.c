//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define GREEN_LIGHT_DURATION 5
#define YELLOW_LIGHT_DURATION 2
#define RED_LIGHT_DURATION 5
#define PEDESTRIAN_WAIT_TIME 10

sem_t traffic_light;
sem_t pedestrian_light;

void* traffic_controller(void* arg) {
    while (1) {
        // Green light for vehicles
        printf("Traffic Light: GREEN\n");
        sem_post(&traffic_light);
        sleep(GREEN_LIGHT_DURATION);
        
        // Yellow light for vehicles
        printf("Traffic Light: YELLOW\n");
        sleep(YELLOW_LIGHT_DURATION);
        
        // Red light for vehicles
        printf("Traffic Light: RED\n");
        sem_wait(&pedestrian_light);
        printf("Traffic Light: RED - Pedestrian can cross\n");
        sleep(RED_LIGHT_DURATION);
    }
    return NULL;
}

void* pedestrian_controller(void* arg) {
    while (1) {
        // Wait for the signal to cross
        sleep(PEDESTRIAN_WAIT_TIME);
        sem_post(&pedestrian_light);
        printf("Pedestrian Light: WALK\n");
        sleep(5); // Time to cross the street
        printf("Pedestrian Light: STOP\n");
    }
    return NULL;
}

int main() {
    pthread_t traffic_thread, pedestrian_thread;

    // Initialize semaphores
    sem_init(&traffic_light, 0, 0);
    sem_init(&pedestrian_light, 0, 0);

    // Create threads for traffic light and pedestrian crossing
    pthread_create(&traffic_thread, NULL, traffic_controller, NULL);
    pthread_create(&pedestrian_thread, NULL, pedestrian_controller, NULL);

    // Join threads to the main thread
    pthread_join(traffic_thread, NULL);
    pthread_join(pedestrian_thread, NULL);
    
    // Destroy semaphores
    sem_destroy(&traffic_light);
    sem_destroy(&pedestrian_light);

    return 0;
}