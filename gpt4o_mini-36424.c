//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define ROAD_LENGTH 20
#define NUM_VEHICLES 5
#define NUM_LOOPS 10

typedef struct {
    int id;
    int position;
    int speed;
} Vehicle;

Vehicle vehicles[NUM_VEHICLES];

void* move_vehicle(void* arg) {
    Vehicle* vehicle = (Vehicle*)arg;
    for (int i = 0; i < NUM_LOOPS; ++i) {
        vehicle->position += vehicle->speed;
        if (vehicle->position >= ROAD_LENGTH) {
            vehicle->position = 0; // Loop back
        }
        sleep(1); // Simulate time taken to move
    }
    return NULL;
}

void print_road() {
    char road[ROAD_LENGTH + 1];
    
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = '.';
    }
    road[ROAD_LENGTH] = '\0';

    for (int i = 0; i < NUM_VEHICLES; i++) {
        road[vehicles[i].position] = 'A' + vehicles[i].id; // Fill with vehicle ID
    }

    printf("\r%s", road);
    fflush(stdout);
}

int main() {
    pthread_t threads[NUM_VEHICLES];

    // Initialize vehicles
    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicles[i].id = i;
        vehicles[i].position = 0;
        vehicles[i].speed = (rand() % 3) + 1; // Speed between 1 and 3
        pthread_create(&threads[i], NULL, move_vehicle, &vehicles[i]);
    }

    // Simulate the road state
    for (int i = 0; i < NUM_LOOPS * 2; ++i) {
        print_road();
        usleep(200000); // Brief pause for visibility
    }

    // Clean up threads
    for (int i = 0; i < NUM_VEHICLES; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("\nSimulation finished. Thank you for observing the traffic flow!\n");
    return 0;
}