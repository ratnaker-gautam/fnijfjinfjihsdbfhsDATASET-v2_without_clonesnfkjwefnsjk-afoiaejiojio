//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

#define ROAD_LENGTH 1000
#define NUM_CARS 100

typedef struct {
    int position;
    int speed;
} car;

int main() {
    // Initialize the road
    int road[ROAD_LENGTH];
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = 0;
    }

    // Initialize the cars
    car cars[NUM_CARS];
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position = rand() % ROAD_LENGTH;
        cars[i].speed = rand() % 10 + 1;
    }

    // Run the simulation
    for (int t = 0; t < 1000; t++) {
        // Update the positions of the cars
        for (int i = 0; i < NUM_CARS; i++) {
            cars[i].position += cars[i].speed;

            // Check if the car has reached the end of the road
            if (cars[i].position >= ROAD_LENGTH) {
                cars[i].position = 0;
            }

            // Check if the car has crashed into another car
            for (int j = i + 1; j < NUM_CARS; j++) {
                if (cars[i].position == cars[j].position) {
                    cars[i].speed = 0;
                    cars[j].speed = 0;
                }
            }
        }

        // Draw the road
        for (int i = 0; i < ROAD_LENGTH; i++) {
            road[i] = 0;
        }

        for (int i = 0; i < NUM_CARS; i++) {
            road[cars[i].position] = 1;
        }

        for (int i = 0; i < ROAD_LENGTH; i++) {
            printf("%d", road[i]);
        }

        printf("\n");
    }

    return 0;
}