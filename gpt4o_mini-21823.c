//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define RED_LIGHT_DURATION 5    // Duration for red light in seconds
#define GREEN_LIGHT_DURATION 5  // Duration for green light in seconds
#define YELLOW_LIGHT_DURATION 2 // Duration for yellow light in seconds

sem_t red_light_semaphore;
sem_t green_light_semaphore;
sem_t yellow_light_semaphore;

void* traffic_light_controller(void* arg) {
    while (1) {
        // Red Light
        sem_post(&red_light_semaphore);
        printf("Traffic Light: RED\n");
        sleep(RED_LIGHT_DURATION); // Red light duration
        
        // Switch to Green Light
        sem_wait(&red_light_semaphore);
        sem_post(&green_light_semaphore);
        printf("Traffic Light: GREEN\n");
        sleep(GREEN_LIGHT_DURATION); // Green light duration
        
        // Switch to Yellow Light
        sem_wait(&green_light_semaphore);
        sem_post(&yellow_light_semaphore);
        printf("Traffic Light: YELLOW\n");
        sleep(YELLOW_LIGHT_DURATION); // Yellow light duration
        
        // Cycle back to Red Light
        sem_wait(&yellow_light_semaphore);
    }
    return NULL;
}

void* vehicle(void* arg) {
    while (1) {
        // Wait for the green light to proceed
        sem_wait(&green_light_semaphore);
        
        printf("Vehicle %ld is passing through the intersection.\n", (long)arg);
        sleep(1); // Simulate the time taken for the vehicle to pass
        
        // Vehicle has passed
        sem_post(&green_light_semaphore);
        sleep(1); // Simulate a vehicle delay before the next vehicle arrives
    }
    return NULL;
}

int main() {
    pthread_t controller_thread;
    pthread_t vehicles[10];
    int result;

    // Initialize semaphores
    sem_init(&red_light_semaphore, 0, 1);   // Initial count for red light
    sem_init(&green_light_semaphore, 0, 0); // Initial count for green light
    sem_init(&yellow_light_semaphore, 0, 0);// Initial count for yellow light

    // Create the traffic light controller thread
    result = pthread_create(&controller_thread, NULL, traffic_light_controller, NULL);
    if (result != 0) {
        perror("Failed to create traffic light controller thread");
        exit(EXIT_FAILURE);
    }
    
    // Create vehicle threads
    for (long i = 0; i < 10; i++) {
        result = pthread_create(&vehicles[i], NULL, vehicle, (void*)i);
        if (result != 0) {
            perror("Failed to create vehicle thread");
            exit(EXIT_FAILURE);
        }
    }

    // Wait for the controller thread to finish
    pthread_join(controller_thread, NULL);

    // Wait for all vehicle threads to finish (they won't, infinite loop)
    for (int i = 0; i < 10; i++) {
        pthread_join(vehicles[i], NULL);
    }

    // Destroy semaphores (unreachable in this scenario)
    sem_destroy(&red_light_semaphore);
    sem_destroy(&green_light_semaphore);
    sem_destroy(&yellow_light_semaphore);

    return 0;
}