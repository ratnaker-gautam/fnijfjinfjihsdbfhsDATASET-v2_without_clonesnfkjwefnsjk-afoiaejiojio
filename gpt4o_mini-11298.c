//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_VEHICLES 10
#define SOUTH 0
#define EAST 1
#define NORTH 2
#define WEST 3

sem_t intersection_sem; // Semaphore to control intersection access
int vehicle_count = 0;   // Counter for vehicles in intersection

void* vehicle(void* arg) {
    int direction = (int)(long)arg; // Get direction from argument

    sem_wait(&intersection_sem); // Request access to intersection
    printf("Vehicle coming from %s approaching the intersection.\n", 
        (direction == SOUTH) ? "South" : 
        (direction == EAST) ? "East" : 
        (direction == NORTH) ? "North" : "West");
    
    vehicle_count++; // Increment vehicle count in intersection
    printf("Vehicle from %s entered the intersection. Count: %d\n", 
        (direction == SOUTH) ? "South" : 
        (direction == EAST) ? "East" : 
        (direction == NORTH) ? "North" : "West", vehicle_count);
    
    sleep(2); // Simulate time in intersection

    vehicle_count--; // Decrement vehicle count in intersection
    printf("Vehicle from %s exiting the intersection. Count: %d\n", 
        (direction == SOUTH) ? "South" : 
        (direction == EAST) ? "East" : 
        (direction == NORTH) ? "North" : "West", vehicle_count);
    
    sem_post(&intersection_sem); // Release access to intersection
    return NULL;
}

int main() {
    pthread_t vehicles[NUM_VEHICLES];
    sem_init(&intersection_sem, 0, 1); // Initialize semaphore

    // Generate vehicles with random directions
    for (int i = 0; i < NUM_VEHICLES; i++) {
        int direction = rand() % 4; // Random direction (0-3)
        pthread_create(&vehicles[i], NULL, vehicle, (void*)(long)direction);
        usleep(500000); // 0.5 second interval between vehicles
    }

    // Wait for all vehicles to complete
    for (int i = 0; i < NUM_VEHICLES; i++) {
        pthread_join(vehicles[i], NULL);
    }

    sem_destroy(&intersection_sem); // Clean up semaphore
    printf("All vehicles have passed through the intersection smoothly.\n");

    return 0;
}