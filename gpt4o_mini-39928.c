//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define NUM_VEHICLES 5
#define ROAD_LENGTH 20
#define MAX_SPEED 3

sem_t road_semaphore;
int road[ROAD_LENGTH];

typedef struct {
    int id;
    int speed;
    int position;
} Vehicle;

void* drive(void* arg) {
    Vehicle* vehicle = (Vehicle*)arg;

    while (1) {
        // Request permission to enter the road
        sem_wait(&road_semaphore);
        
        if (vehicle->position < ROAD_LENGTH) {
            // Move vehicle forward
            vehicle->position += vehicle->speed;

            if (vehicle->position >= ROAD_LENGTH) {
                vehicle->position = ROAD_LENGTH - 1;  // Stay within bounds
            }

            // Update road state
            road[vehicle->position] = vehicle->id;
            printf("Vehicle %d is at position %d\n", vehicle->id, vehicle->position);
        }

        // Leave the road
        sem_post(&road_semaphore);

        // Simulate some delay based on vehicle speed
        usleep(1000000 / vehicle->speed); 
    }
}

int main() {
    pthread_t vehicles[NUM_VEHICLES];
    Vehicle vehicle_data[NUM_VEHICLES];

    // Initialize the road semaphore
    sem_init(&road_semaphore, 0, 1);
    srand(time(NULL));

    // Initialize vehicles
    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicle_data[i].id = i + 1;
        vehicle_data[i].speed = rand() % MAX_SPEED + 1; // Speed between 1 and MAX_SPEED
        vehicle_data[i].position = 0; // Start at position 0
        road[0] = -1; // Initialize road with no vehicles
        pthread_create(&vehicles[i], NULL, drive, &vehicle_data[i]);
    }

    // Allow vehicles to drive for some time before exiting program
    sleep(10);

    // Cleanup
    for (int i = 0; i < NUM_VEHICLES; i++) {
        pthread_cancel(vehicles[i]);
    }
    sem_destroy(&road_semaphore);

    printf("Traffic flow simulation ended.\n");
    return 0;
}