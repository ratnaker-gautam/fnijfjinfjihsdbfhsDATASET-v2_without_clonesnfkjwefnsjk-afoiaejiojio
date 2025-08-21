//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <string.h>

#define MAX_VEHICLES 50
#define ROAD_LENGTH 100
#define INIT_VEHICLE_COUNT 10

typedef struct {
    int id;                  // Vehicle ID
    int position;           // Position on the road
    int speed;              // Speed of the vehicle
    char type[10];          // Type of vehicle (CAR, TRUCK, FLYER)
} Vehicle;

Vehicle vehicles[MAX_VEHICLES];
pthread_mutex_t lock;

void *move_vehicle(void *arg) {
    Vehicle *vehicle = (Vehicle *)arg;

    while (vehicle->position < ROAD_LENGTH) {
        usleep(100000); // Sleep for 100ms
        pthread_mutex_lock(&lock);
        vehicle->position += vehicle->speed;

        if(vehicle->position > ROAD_LENGTH) vehicle->position = ROAD_LENGTH;
        printf("Vehicle ID: %d (Type: %s) has moved to position %d\n", 
               vehicle->id, vehicle->type, vehicle->position);
        pthread_mutex_unlock(&lock);
    }

    return NULL;
}

void initialize_vehicles() {
    for (int i = 0; i < INIT_VEHICLE_COUNT; i++) {
        vehicles[i].id = i + 1;
        vehicles[i].speed = rand() % 5 + 1; // Speed between 1 and 5
        vehicles[i].position = 0;

        // Randomly assign vehicle type
        if (rand() % 3 == 0) strcpy(vehicles[i].type, "CAR");
        else if (rand() % 3 == 1) strcpy(vehicles[i].type, "TRUCK");
        else strcpy(vehicles[i].type, "FLYER");

        pthread_t tid;
        pthread_create(&tid, NULL, move_vehicle, (void *)&vehicles[i]);
    }
}

void display_simulation_status() {
    while (1) {
        usleep(500000); // Refresh status every 500ms
        pthread_mutex_lock(&lock);
        printf("\n--- Simulation Status ---\n");
        for (int i = 0; i < INIT_VEHICLE_COUNT; i++) {
            printf("Vehicle ID: %d (Type: %s) at Position: %d\n", 
                   vehicles[i].id, vehicles[i].type, vehicles[i].position);
        }
        pthread_mutex_unlock(&lock);
    }
}

int main() {
    srand(time(NULL));
    pthread_mutex_init(&lock, NULL);

    initialize_vehicles();

    // Run status display in a separate thread
    pthread_t display_tid;
    pthread_create(&display_tid, NULL, (void*)display_simulation_status, NULL);

    // Wait for all vehicles to finish
    for (int i = 0; i < INIT_VEHICLE_COUNT; i++) {
        pthread_t tid;
        pthread_join(tid, NULL);
    }

    pthread_mutex_destroy(&lock);
    return 0;
}