//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define NUM_CARS 10
#define ROAD_LENGTH 20
#define MAX_SPEED 5

sem_t road_sem;
int road[ROAD_LENGTH] = {0}; // 0 means empty, 1 means occupied by a car
int car_positions[NUM_CARS];

void* car_thread(void* arg) {
    int id = *((int*)arg);
    int position = 0;
    int speed = rand() % MAX_SPEED + 1; // Get random speed between 1 and MAX_SPEED

    while (position < ROAD_LENGTH) {
        sem_wait(&road_sem);
        
        // Check if position is free
        if (road[position] == 0) {
            road[position] = 1; // Occupy the position
            car_positions[id] = position; // Update car's position
            printf("Car %d has entered the road at position %d\n", id, position);
        } else {
            printf("Car %d at position %d cannot enter, road is occupied.\n", id, position);
        }

        sem_post(&road_sem);
        
        // Move the car forward based on its speed
        sleep(1);
        sem_wait(&road_sem);
        
        // Free the current position
        road[position] = 0;
        printf("Car %d is leaving position %d\n", id, position);
        
        position += speed; // Move according to speed
        if (position >= ROAD_LENGTH) {
            position = ROAD_LENGTH - 1; // Stay on the road if exceeding length
        }
        
        // Check next position
        if (position < ROAD_LENGTH) {
            road[position] = 1; // Occupy new position
            printf("Car %d has moved to position %d\n", id, position);
        }

        sem_post(&road_sem);
    }
    
    printf("Car %d has exited the road.\n", id);
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t cars[NUM_CARS];
    int car_ids[NUM_CARS];

    // Initialize semaphore
    sem_init(&road_sem, 0, 1);

    // Create car threads
    for (int i = 0; i < NUM_CARS; i++) {
        car_ids[i] = i;
        pthread_create(&cars[i], NULL, car_thread, &car_ids[i]);
    }

    // Wait for car threads to complete
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(cars[i], NULL);
    }

    // Destroy semaphore
    sem_destroy(&road_sem);
    
    return 0;
}