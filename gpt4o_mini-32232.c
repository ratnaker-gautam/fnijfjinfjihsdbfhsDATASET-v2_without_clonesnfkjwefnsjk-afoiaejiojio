//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <stdbool.h>

#define ROAD_LENGTH 100
#define NUM_VEHICLES 5
#define NUM_ITERATIONS 50

typedef struct {
    int id;
    int position;
    int speed;
    bool isMoving;
} Vehicle;

Vehicle vehicles[NUM_VEHICLES];
pthread_mutex_t lock;

void* drive(void* arg) {
    Vehicle* vehicle = (Vehicle*) arg;

    for (int i = 0; i < NUM_ITERATIONS; i++) {
        pthread_mutex_lock(&lock);

        // Randomly determine speed and whether to move
        vehicle->speed = rand() % 3 + 1; // Speed between 1 and 3
        vehicle->isMoving = (rand() % 2); // Randomly decide to move or not

        if (vehicle->isMoving) {
            vehicle->position = (vehicle->position + vehicle->speed) % ROAD_LENGTH;
            printf("Vehicle %d moved to position %d with speed %d\n", vehicle->id, vehicle->position, vehicle->speed);
        } else {
            printf("Vehicle %d is stationary at position %d\n", vehicle->id, vehicle->position);
        }

        pthread_mutex_unlock(&lock);
        sleep(1);
    }

    return NULL;
}

void printRoad() {
    pthread_mutex_lock(&lock);
    char road[ROAD_LENGTH];
    
    // Initialize the road with '-' for empty spaces
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = '-';
    }

    // Mark vehicle positions on the road
    for (int i = 0; i < NUM_VEHICLES; i++) {
        if (vehicles[i].isMoving) {
            road[vehicles[i].position] = '0' + vehicles[i].id; // Use vehicle ID as character
        }
    }
    
    road[ROAD_LENGTH] = '\0'; // Null-terminate the string
    printf("Road Status: [%s]\n", road);

    pthread_mutex_unlock(&lock);
}

int main() {
    srand(time(NULL));
    pthread_t threads[NUM_VEHICLES];
    pthread_mutex_init(&lock, NULL);

    // Initialize vehicles
    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicles[i].id = i;
        vehicles[i].position = rand() % ROAD_LENGTH; // Random initial position
        vehicles[i].speed = 0;
        vehicles[i].isMoving = false;
    }

    // Create threads for each vehicle
    for (int i = 0; i < NUM_VEHICLES; i++) {
        pthread_create(&threads[i], NULL, drive, (void*) &vehicles[i]);
    }

    // Main loop to print the road status
    for (int i = 0; i < NUM_ITERATIONS; i++) {
        printRoad();
        sleep(1);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_VEHICLES; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    return 0;
}