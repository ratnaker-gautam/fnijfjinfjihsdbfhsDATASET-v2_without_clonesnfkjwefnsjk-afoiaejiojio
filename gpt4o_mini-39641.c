//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <stdbool.h>

#define ROAD_LENGTH 10
#define NUM_VEHICLES 5
#define NUM_LAPS 5
#define SLEEP_TIME 1   // Sleep time in seconds

typedef struct {
    int id;
    int position;
    bool finished;
} Vehicle;

Vehicle vehicles[NUM_VEHICLES];
pthread_mutex_t road_mutex;

void* drive(void* arg) {
    Vehicle* vehicle = (Vehicle*) arg;
    
    for (int lap = 0; lap < NUM_LAPS; lap++) {
        for (int i = 0; i < ROAD_LENGTH; i++) {
            pthread_mutex_lock(&road_mutex);
            
            vehicle->position = (vehicle->position + 1) % ROAD_LENGTH;
            printf("Vehicle %d is at position %d\n", vehicle->id, vehicle->position);
            
            pthread_mutex_unlock(&road_mutex);
            sleep(SLEEP_TIME);
        }
    }
    
    vehicle->finished = true;
    printf("Vehicle %d has finished the race!\n", vehicle->id);
    return NULL;
}

void initialize_vehicles() {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicles[i].id = i + 1;
        vehicles[i].position = 0;
        vehicles[i].finished = false;
    }
}

void display_positions() {
    while (true) {
        pthread_mutex_lock(&road_mutex);
        printf("\nCurrent positions of vehicles:\n");
        for (int i = 0; i < NUM_VEHICLES; i++) {
            printf("Vehicle %d is at position %d (Finished: %s)\n", vehicles[i].id, vehicles[i].position, vehicles[i].finished ? "Yes" : "No");
        }
        pthread_mutex_unlock(&road_mutex);
        
        sleep(SLEEP_TIME);
        
        bool all_finished = true;
        for (int i = 0; i < NUM_VEHICLES; i++) {
            if (!vehicles[i].finished) {
                all_finished = false;
                break;
            }
        }
        
        if (all_finished) {
            break;
        }
    }
}

int main() {
    pthread_t vehicle_threads[NUM_VEHICLES];
    pthread_mutex_init(&road_mutex, NULL);
    
    initialize_vehicles();
    
    for (int i = 0; i < NUM_VEHICLES; i++) {
        pthread_create(&vehicle_threads[i], NULL, drive, (void*)&vehicles[i]);
    }
    
    display_positions();
    
    for (int i = 0; i < NUM_VEHICLES; i++) {
        pthread_join(vehicle_threads[i], NULL);
    }
    
    pthread_mutex_destroy(&road_mutex);
    printf("All vehicles have completed their laps. Simulation finished.\n");
    
    return 0;
}