//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 4
#define NUM_LANES 2
#define NUM_CARS 50

// Define road structure
typedef struct {
    int cars[NUM_LANES]; // Number of cars in each lane
    int speed[NUM_LANES]; // Speed of cars in each lane
} Road;

// Initialize road with default values
void init_road(Road *road) {
    for (int i = 0; i < NUM_LANES; i++) {
        road->cars[i] = 0;
        road->speed[i] = 50;
    }
}

// Update road based on given rules
void update_road(Road *road, int delta_t) {
    for (int i = 0; i < NUM_LANES; i++) {
        int num_cars = road->cars[i];
        int speed = road->speed[i];
        int distance = speed * delta_t;

        // Move cars forward
        for (int j = 0; j < num_cars; j++) {
            road->speed[i] += 1;
        }

        // Check for collisions
        for (int j = 0; j < num_cars; j++) {
            if (road->speed[i] > speed) {
                printf("Collision detected on road %d, lane %d\n", i+1, j+1);
            }
        }

        // Update speed based on distance traveled
        road->speed[i] -= distance;
        if (road->speed[i] < 0) {
            road->speed[i] = 0;
        }
    }
}

// Main function
int main() {
    srand(time(NULL));

    // Initialize roads
    Road roads[NUM_ROADS];
    for (int i = 0; i < NUM_ROADS; i++) {
        init_road(&roads[i]);
    }

    // Simulate traffic flow
    int num_cars_added = 0;
    while (num_cars_added < NUM_CARS) {
        int road_idx = rand() % NUM_ROADS;
        int lane_idx = rand() % NUM_LANES;

        if (roads[road_idx].cars[lane_idx] < NUM_LANES) {
            roads[road_idx].cars[lane_idx]++;
            num_cars_added++;
        }
    }

    // Update roads
    int delta_t = 10; // Time interval for update (in seconds)
    for (int i = 0; i < NUM_ROADS; i++) {
        update_road(&roads[i], delta_t);
    }

    return 0;
}