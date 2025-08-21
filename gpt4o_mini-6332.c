//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define MAX_VEHICLES 10
#define GREEN_LIGHT_DURATION 5
#define YELLOW_LIGHT_DURATION 2
#define RED_LIGHT_DURATION 5

typedef enum { RED, GREEN, YELLOW } TrafficLight;

typedef struct {
    int id;
    int position;
} Vehicle;

TrafficLight currentLight = RED;
Vehicle vehicles[MAX_VEHICLES];
int vehicleCount = 0;

// Function for simulating a vehicle's movement
void *moveVehicle(void *arg) {
    Vehicle *vehicle = (Vehicle *)arg;
    
    while (vehicle->position < 100) {
        if (currentLight == GREEN) {
            vehicle->position += 5; // Move faster on green light
        } else if (currentLight == YELLOW) {
            vehicle->position += 2; // Slow down for yellow light
        } else {
            printf("Vehicle %d is waiting at red light.\n", vehicle->id);
        }
        printf("Vehicle %d is at position %d.\n", vehicle->id, vehicle->position);
        sleep(1);
    }
    
    printf("Vehicle %d has exited the intersection.\n", vehicle->id);
    return NULL;
}

// Function to change the traffic light
void *trafficControl(void *arg) {
    while (1) {
        currentLight = GREEN;
        printf("Traffic light is GREEN!\n");
        sleep(GREEN_LIGHT_DURATION);
        
        currentLight = YELLOW;
        printf("Traffic light is YELLOW!\n");
        sleep(YELLOW_LIGHT_DURATION);
        
        currentLight = RED;
        printf("Traffic light is RED!\n");
        sleep(RED_LIGHT_DURATION);
    }
    return NULL;
}

// Main function
int main() {
    pthread_t vehicleThreads[MAX_VEHICLES];
    pthread_t trafficLightThread;

    // Initialize random seed
    srand(time(NULL));
    
    // Create vehicles
    vehicleCount = rand() % MAX_VEHICLES + 1; // Random number of vehicles (1 to MAX_VEHICLES)
    for (int i = 0; i < vehicleCount; i++) {
        vehicles[i].id = i + 1;
        vehicles[i].position = 0;
        pthread_create(&vehicleThreads[i], NULL, moveVehicle, (void *)&vehicles[i]);
    }

    // Create traffic control thread
    pthread_create(&trafficLightThread, NULL, trafficControl, NULL);
    
    // Wait for all vehicle threads to finish
    for (int i = 0; i < vehicleCount; i++) {
        pthread_join(vehicleThreads[i], NULL);
    }

    // Clean up the traffic control thread
    pthread_cancel(trafficLightThread);
    
    printf("All vehicles have exited the intersection.\n");
    return 0;
}