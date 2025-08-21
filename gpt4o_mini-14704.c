//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_CARS 10
#define GREEN_LIGHT_DURATION 5
#define RED_LIGHT_DURATION 5

sem_t traffic_light;
pthread_mutex_t mutex;

void* car(void* id) {
    int car_id = *(int*)id;
    
    while (1) {
        printf("Car %d is waiting at the intersection.\n", car_id);
        sem_wait(&traffic_light);
        
        pthread_mutex_lock(&mutex);
        printf("Car %d is passing through the intersection.\n", car_id);
        pthread_mutex_unlock(&mutex);
        
        sleep(1); // Simulating time taken to cross the intersection
        
        printf("Car %d has cleared the intersection.\n", car_id);
        sem_post(&traffic_light);
        
        sleep(rand() % (RED_LIGHT_DURATION + 1)); // Random wait after passing
    }
    
    return NULL;
}

void* traffic_control(void* arg) {
    while (1) {
        printf("Traffic light is GREEN. Cars can go...\n");
        sem_post(&traffic_light); // Allow cars to go
        
        sleep(GREEN_LIGHT_DURATION);
        
        printf("Traffic light is RED. Cars must stop...\n");
        // Lock the semaphore to stop cars from entering the intersection
        for (int i = 0; i < NUM_CARS; i++) {
            sem_wait(&traffic_light);
        }
        
        sleep(RED_LIGHT_DURATION);
    }
    
    return NULL;
}

int main() {
    pthread_t car_threads[NUM_CARS];
    pthread_t traffic_thread;
    int car_ids[NUM_CARS];

    // Initialize semaphore and mutex
    sem_init(&traffic_light, 0, 0); // Start with the light RED
    pthread_mutex_init(&mutex, NULL);

    // Create the traffic control thread
    pthread_create(&traffic_thread, NULL, traffic_control, NULL);
    
    // Create car threads
    for (int i = 0; i < NUM_CARS; i++) {
        car_ids[i] = i + 1; // Assign car IDs starting from 1
        pthread_create(&car_threads[i], NULL, car, &car_ids[i]);
    }

    // Wait for all car threads to finish
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(car_threads[i], NULL);
    }

    // Clean up
    pthread_cancel(traffic_thread);
    sem_destroy(&traffic_light);
    pthread_mutex_destroy(&mutex);
    
    return 0;
}