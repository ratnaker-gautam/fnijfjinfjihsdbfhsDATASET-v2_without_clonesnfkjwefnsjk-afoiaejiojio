//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define ROAD_LENGTH 20
#define NUM_CARS 5
#define EMPTY ' '
#define CAR 'C'

char road[ROAD_LENGTH];
sem_t sem_road;

void* car_movement(void* arg) {
    int id = *((int*)arg);
    int position = 0;

    while (position < ROAD_LENGTH) {
        sem_wait(&sem_road); // Wait to access the road

        // Print current state of the road
        printf("\033[H\033[J");  // Clear the screen
        road[position] = CAR;    // Place the car on the road
        printf("Road Status: ");
        for (int i = 0; i < ROAD_LENGTH; i++) {
            printf("%c", road[i]);
        }
        printf("\n");
        fflush(stdout);          // Ensure printing occurs immediately

        usleep(500000);         // Simulate car speed

        // Remove car from current position
        road[position] = EMPTY;

        // Move car to the right
        position++;
        sem_post(&sem_road);    // Release the road
    }

    return NULL;
}

int main() {
    pthread_t cars[NUM_CARS];
    int car_ids[NUM_CARS];
    
    // Initialize the road and semaphore
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = EMPTY;
    }
    sem_init(&sem_road, 0, 1); // Initialize semaphore to allow 1 car at a time

    // Create car threads
    for (int i = 0; i < NUM_CARS; i++) {
        car_ids[i] = i;
        pthread_create(&cars[i], NULL, car_movement, &car_ids[i]);
    }

    // Wait for all cars to finish
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(cars[i], NULL);
    }

    // Cleanup
    sem_destroy(&sem_road);

    return 0;
}