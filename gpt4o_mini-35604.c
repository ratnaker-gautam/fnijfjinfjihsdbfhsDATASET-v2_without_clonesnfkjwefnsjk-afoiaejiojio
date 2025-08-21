//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

#define MAX_VEHICLES 5
#define MOVE_DISTANCE 1
#define SLEEP_DURATION 1

typedef struct {
    int id;
    int position;
    char name[20];
    pthread_mutex_t* mutex;
} Vehicle;

void* move_vehicle(void* arg) {
    Vehicle* vehicle = (Vehicle*)arg;

    while (1) {
        pthread_mutex_lock(vehicle->mutex);
        vehicle->position += MOVE_DISTANCE;
        printf("%s (Vehicle ID: %d) moved to position %d\n", vehicle->name, vehicle->id, vehicle->position);
        pthread_mutex_unlock(vehicle->mutex);
        
        sleep(SLEEP_DURATION);
    }
    return NULL;
}

void* display_position(void* arg) {
    Vehicle* vehicles = (Vehicle*)arg;
    
    while (1) {
        sleep(2);
        printf("\nCurrent Positions:\n");
        for (int i = 0; i < MAX_VEHICLES; i++) {
            pthread_mutex_lock(&vehicles[i].mutex);
            printf("Vehicle ID: %d, Name: %s, Position: %d\n", vehicles[i].id, vehicles[i].name, vehicles[i].position);
            pthread_mutex_unlock(&vehicles[i].mutex);
        }
        printf("\n");
    }
    return NULL;
}

int main() {
    pthread_t vehicle_threads[MAX_VEHICLES];
    pthread_t display_thread;
    Vehicle vehicles[MAX_VEHICLES];
    pthread_mutex_t mutexes[MAX_VEHICLES];

    // Initialize vehicles and mutexes
    for (int i = 0; i < MAX_VEHICLES; i++) {
        snprintf(vehicles[i].name, sizeof(vehicles[i].name), "Vehicle_%d", i + 1);
        vehicles[i].id = i + 1;
        vehicles[i].position = 0;
        vehicles[i].mutex = &mutexes[i];

        pthread_mutex_init(&mutexes[i], NULL);
    }

    // Create threads for each vehicle
    for (int i = 0; i < MAX_VEHICLES; i++) {
        pthread_create(&vehicle_threads[i], NULL, move_vehicle, (void*)&vehicles[i]);
    }

    // Create a thread to display positions
    pthread_create(&display_thread, NULL, display_position, (void*)vehicles);

    // Join threads (although they run indefinitely, we'll use this to clean up in a real application)
    for (int i = 0; i < MAX_VEHICLES; i++) {
        pthread_join(vehicle_threads[i], NULL);
    }
    pthread_join(display_thread, NULL);

    // Cleanup mutexes
    for (int i = 0; i < MAX_VEHICLES; i++) {
        pthread_mutex_destroy(&mutexes[i]);
    }

    return 0;
}