//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>

// Road parameters
#define ROAD_LENGTH 1000 // in meters
#define NUM_LANES 3
#define LANE_WIDTH 3 // in meters

// Traffic light parameters
#define MIN_GREEN_TIME 10 // in seconds
#define MAX_GREEN_TIME 30 // in seconds

// Vehicle parameters
#define MIN_SPEED 10 // in m/s
#define MAX_SPEED 20 // in m/s
#define MIN_DISTANCE 5 // in meters

// Simulation parameters
#define NUM_VEHICLES 100
#define SIMULATION_TIME 3600 // in seconds

// Semaphores
sem_t traffic_light;
sem_t road_mutex;

// Mutex
pthread_mutex_t vehicle_mutex;

// Data structures
typedef struct {
    int id;
    int lane;
    int position;
    int speed;
} Vehicle;

Vehicle vehicles[NUM_VEHICLES];

// Function declarations
void* vehicle_thread(void* arg);
void init_vehicles();
void init_traffic_light();
void init_road_mutex();
void init_vehicle_mutex();
void cleanup();

// Main function
int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Initialize data structures
    init_vehicles();
    init_traffic_light();
    init_road_mutex();
    init_vehicle_mutex();

    // Create vehicle threads
    pthread_t threads[NUM_VEHICLES];
    for (int i = 0; i < NUM_VEHICLES; i++) {
        pthread_create(&threads[i], NULL, vehicle_thread, (void*) &vehicles[i]);
    }

    // Join vehicle threads
    for (int i = 0; i < NUM_VEHICLES; i++) {
        pthread_join(threads[i], NULL);
    }

    // Cleanup
    cleanup();

    return 0;
}

// Vehicle thread function
void* vehicle_thread(void* arg) {
    Vehicle* vehicle = (Vehicle*) arg;

    // Initialize vehicle
    vehicle->position = 0;
    vehicle->speed = rand() % (MAX_SPEED - MIN_SPEED) + MIN_SPEED;

    // Main loop
    while (vehicle->position < ROAD_LENGTH) {
        // Acquire road mutex
        sem_wait(&road_mutex);

        // Check for vehicles in front
        int distance_to_front = ROAD_LENGTH;
        for (int i = vehicle->lane - 1; i >= 0; i--) {
            for (int j = 0; j < NUM_VEHICLES; j++) {
                if (vehicles[j].lane == i && vehicles[j].position > vehicle->position) {
                    distance_to_front = vehicles[j].position - vehicle->position;
                    break;
                }
            }
        }

        // Adjust speed based on distance to front
        if (distance_to_front < vehicle->speed * MIN_DISTANCE) {
            vehicle->speed = distance_to_front / MIN_DISTANCE;
        }

        // Move vehicle forward
        vehicle->position += vehicle->speed;

        // Release road mutex
        sem_post(&road_mutex);

        // Check for traffic light
        if (vehicle->position >= ROAD_LENGTH / 2) {
            sem_wait(&traffic_light);
        }

        // Sleep for a while
        usleep(rand() % 100000);
    }

    // Cleanup
    pthread_mutex_lock(&vehicle_mutex);
    printf("Vehicle %d reached the end of the road.\n", vehicle->id);
    pthread_mutex_unlock(&vehicle_mutex);

    return NULL;
}

// Initialize vehicles
void init_vehicles() {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicles[i].id = i;
        vehicles[i].lane = rand() % NUM_LANES;
        vehicles[i].position = 0;
        vehicles[i].speed = rand() % (MAX_SPEED - MIN_SPEED) + MIN_SPEED;
    }
}

// Initialize traffic light
void init_traffic_light() {
    sem_init(&traffic_light, 0, 1);
}

// Initialize road mutex
void init_road_mutex() {
    sem_init(&road_mutex, 0, 1);
}

// Initialize vehicle mutex
void init_vehicle_mutex() {
    pthread_mutex_init(&vehicle_mutex, NULL);
}

// Cleanup
void cleanup() {
    sem_destroy(&traffic_light);
    sem_destroy(&road_mutex);
    pthread_mutex_destroy(&vehicle_mutex);
}