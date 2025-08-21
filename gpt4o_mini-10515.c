//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>

#define ROAD_LENGTH 50      // Length of the road
#define NUM_CARS 10         // Number of cars in the simulation
#define MAX_SPEED 3         // Maximum speed of the cars

sem_t road[ROAD_LENGTH];    // Assuming each section of the road is a semaphore
int positions[NUM_CARS];     // Positions of cars on the road
int speeds[NUM_CARS];        // Speeds of cars

void* car(void* arg) {
    int id = *((int*)arg);
    free(arg);  // Freeing the dynamically allocated memory for thread id

    while (1) {
        int current_position = positions[id];
        int next_position = current_position + speeds[id];

        // Check for boundaries
        if (next_position >= ROAD_LENGTH) {
            next_position = ROAD_LENGTH - 1; // If out of bounds, stay at the end
        }

        // Try to occupy the next position
        if (sem_trywait(&road[next_position]) == 0) {
            // Successfully acquired next position
            sem_post(&road[current_position]); // Release current position

            // Update positions
            positions[id] = next_position;
            printf("Car %d moved to position %d\n", id, next_position);
        } else {
            printf("Car %d couldn't move from position %d\n", id, current_position);
        }

        // Randomize speed to avoid collisions
        speeds[id] = rand() % MAX_SPEED + 1; // Speed between 1 and MAX_SPEED
        
        sleep(1); // Simulate time taken to move
    }
    return NULL;
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    // Initialize the road semaphores
    for (int i = 0; i < ROAD_LENGTH; i++) {
        sem_init(&road[i], 0, 1); // 1 means that section of the road can be occupied
    }

    // Initialize car positions and speeds
    pthread_t threads[NUM_CARS];
    for (int i = 0; i < NUM_CARS; i++) {
        int* id = malloc(sizeof(int));
        *id = i;
        positions[i] = 0; // Everyone starts at the beginning of the road
        speeds[i] = rand() % MAX_SPEED + 1;  // Random initial speed
        pthread_create(&threads[i], NULL, car, id);
    }

    // Collect threads (this block won't effectively run as cars never stop)
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Cleanup
    for (int i = 0; i < ROAD_LENGTH; i++) {
        sem_destroy(&road[i]);
    }

    return 0;
}