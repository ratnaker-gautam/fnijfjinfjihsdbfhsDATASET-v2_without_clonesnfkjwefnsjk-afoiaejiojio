//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_VEHICLES 10
#define NUM_LANES 3
#define MAX_VEHICLE_LENGTH 5 // maximum length of vehicle in segments
#define MAX_SIMULATION_TIME 30 // in seconds

typedef struct {
    int id;
    int lane;
    int position;
} Vehicle;

Vehicle vehicles[NUM_VEHICLES];
pthread_mutex_t lane_locks[NUM_LANES];
int simulation_time = 0;

void* drive(void* arg) {
    Vehicle* vehicle = (Vehicle*)arg;
    
    while (simulation_time < MAX_SIMULATION_TIME) {
        // Enter lane
        pthread_mutex_lock(&lane_locks[vehicle->lane]);
        
        // Attempt to move forward
        if (vehicle->position < MAX_VEHICLE_LENGTH) {
            vehicle->position++;
            printf("Vehicle %d in lane %d is at position %d\n", vehicle->id, vehicle->lane, vehicle->position);
        } else {
            // Reached the maximum position, stay there and wait for the next time slot
            printf("Vehicle %d in lane %d is at maximum position %d\n", vehicle->id, vehicle->lane, vehicle->position);
        }
        
        // Exit lane
        pthread_mutex_unlock(&lane_locks[vehicle->lane]);
        
        // Sleep for a random time to simulate traffic conditions
        usleep(rand() % 200000); // sleep between 0 to 200ms
    }
    
    return NULL;
}

void* simulate_time(void* arg) {
    while (simulation_time < MAX_SIMULATION_TIME) {
        sleep(1);
        simulation_time++;
        printf("Simulation time: %d seconds\n", simulation_time);
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Initialize mutexes for lanes
    for (int i = 0; i < NUM_LANES; i++) {
        pthread_mutex_init(&lane_locks[i], NULL);
    }

    pthread_t vehicle_threads[NUM_VEHICLES];
    pthread_t time_thread;

    // Create vehicles and threads
    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicles[i].id = i + 1; // Vehicle IDs start from 1
        vehicles[i].lane = rand() % NUM_LANES; // Randomly assign lanes to vehicles
        vehicles[i].position = 0; // Start position
        pthread_create(&vehicle_threads[i], NULL, drive, &vehicles[i]);
    }

    // Start the simulation time thread
    pthread_create(&time_thread, NULL, simulate_time, NULL);

    // Wait for all vehicle threads to finish
    for (int i = 0; i < NUM_VEHICLES; i++) {
        pthread_join(vehicle_threads[i], NULL);
    }

    // Wait for the time management thread to finish
    pthread_join(time_thread, NULL);

    // Clean up mutexes
    for (int i = 0; i < NUM_LANES; i++) {
        pthread_mutex_destroy(&lane_locks[i]);
    }

    printf("Simulation ended after %d seconds.\n", MAX_SIMULATION_TIME);
    return 0;
}