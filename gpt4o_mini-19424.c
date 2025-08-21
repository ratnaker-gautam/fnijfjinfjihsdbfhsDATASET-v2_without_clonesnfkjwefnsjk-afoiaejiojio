//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_CARS 5
#define NUM_LANES 2
#define ROAD_LENGTH 20

sem_t lanes[NUM_LANES];
int road[ROAD_LENGTH];

void* car(void* arg) {
    int car_id = *((int*)arg);
    free(arg);

    for (int i = 0; i < ROAD_LENGTH; i++) {
        if (road[i] == 0) {
            int lane = i % NUM_LANES;
            sem_wait(&lanes[lane]);

            // Move to the road
            for (int j = 0; j < ROAD_LENGTH; j++) {
                if (road[j] == 0) {
                    road[j] = car_id + 1; // Car occupies the road
                    printf("Car %d moved to position %d\n", car_id + 1, j);
                    break;
                }
            }

            sleep(1);  // Simulate time taken to traverse

            // Leave the road
            for (int j = 0; j < ROAD_LENGTH; j++) {
                if (road[j] == car_id + 1) {
                    road[j] = 0; // Car leaves the road
                    printf("Car %d left position %d\n", car_id + 1, j);
                    break;
                }
            }

            sem_post(&lanes[lane]);
            break;  // Car finished its action
        }
    }
    return NULL;
}

int main() {
    pthread_t cars[NUM_CARS];
    for (int i = 0; i < NUM_LANES; i++) {
        sem_init(&lanes[i], 0, 1);  // Initialize lanes with semaphore
    }
    
    // Initialize the road array
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = 0;  // 0 indicates an empty space
    }

    // Create car threads
    for (int i = 0; i < NUM_CARS; i++) {
        int* car_id = malloc(sizeof(int));
        *car_id = i;
        if (pthread_create(&cars[i], NULL, car, car_id) != 0) {
            fprintf(stderr, "Error creating thread for car %d\n", i);
        }
    }

    // Wait for all cars to finish
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(cars[i], NULL);
    }

    // Clean up semaphores
    for (int i = 0; i < NUM_LANES; i++) {
        sem_destroy(&lanes[i]);
    }

    return 0;
}