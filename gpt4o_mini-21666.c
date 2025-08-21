//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define ROAD_LENGTH 100
#define NUM_VEHICLES 5
#define MAX_SPEED 5

typedef struct {
    int id;
    int position;
    int speed;
} Vehicle;

Vehicle vehicles[NUM_VEHICLES];
pthread_mutex_t road_mutex;

void* move_vehicle(void* arg) {
    Vehicle *vehicle = (Vehicle*)arg;
    
    while (1) {
        pthread_mutex_lock(&road_mutex);

        // Check the position and move the vehicle
        if (vehicle->position < ROAD_LENGTH - 1) {
            vehicle->speed = rand() % MAX_SPEED + 1; // Random speed from 1 to MAX_SPEED
            vehicle->position += vehicle->speed;

            // Keep the position within road limits
            if (vehicle->position >= ROAD_LENGTH) {
                vehicle->position = ROAD_LENGTH - 1;
            }
            printf("Vehicle %d at position %d with speed %d\n", vehicle->id, vehicle->position, vehicle->speed);
        }

        pthread_mutex_unlock(&road_mutex);
        usleep(500000); // Sleep for 0.5 seconds
    }

    return NULL;
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    pthread_mutex_init(&road_mutex, NULL);

    pthread_t threads[NUM_VEHICLES];

    // Initialize and create vehicle threads
    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicles[i].id = i + 1;
        vehicles[i].position = 0;
        vehicles[i].speed = 0;

        if (pthread_create(&threads[i], NULL, move_vehicle, (void*)&vehicles[i]) != 0) {
            fprintf(stderr, "Error creating thread for vehicle %d\n", vehicles[i].id);
            return 1;
        }
    }

    // Join threads (this will never be reached in this infinite loop simulation)
    for (int i = 0; i < NUM_VEHICLES; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&road_mutex);
    return 0;
}