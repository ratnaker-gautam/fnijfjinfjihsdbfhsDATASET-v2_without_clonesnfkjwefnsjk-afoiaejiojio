//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_VEHICLES 10
#define NUM_SPOTS 5

sem_t available_spots;
pthread_mutex_t mutex;

void *vehicle(void *id) {
    int vehicle_id = *((int *)id);
    
    // Vehicle trying to enter the roundabout
    printf("Vehicle %d trying to enter the roundabout...\n", vehicle_id);
    sem_wait(&available_spots);
    
    // Critical Section - Vehicle is in the roundabout
    pthread_mutex_lock(&mutex);
    printf("Vehicle %d has entered the roundabout.\n", vehicle_id);
    pthread_mutex_unlock(&mutex);
    
    // Simulate time spent in the roundabout
    sleep(rand() % 3 + 1);
    
    // Vehicle exits the roundabout
    pthread_mutex_lock(&mutex);
    printf("Vehicle %d is exiting the roundabout.\n", vehicle_id);
    pthread_mutex_unlock(&mutex);
    
    sem_post(&available_spots);
    return NULL;
}

int main() {
    pthread_t vehicles[NUM_VEHICLES];
    int vehicle_ids[NUM_VEHICLES];

    // Initialize semaphore and mutex
    sem_init(&available_spots, 0, NUM_SPOTS);
    pthread_mutex_init(&mutex, NULL);

    // Create vehicles (threads)
    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicle_ids[i] = i + 1; // Vehicle IDs start from 1
        if (pthread_create(&vehicles[i], NULL, vehicle, (void *)&vehicle_ids[i]) != 0) {
            fprintf(stderr, "Error creating thread for vehicle %d\n", vehicle_ids[i]);
            return 1;
        }
    }

    // Wait for all vehicles to complete
    for (int i = 0; i < NUM_VEHICLES; i++) {
        pthread_join(vehicles[i], NULL);
    }

    // Cleanup
    sem_destroy(&available_spots);
    pthread_mutex_destroy(&mutex);
    
    printf("All vehicles have exited the roundabout. Simulation complete.\n");
    return 0;
}