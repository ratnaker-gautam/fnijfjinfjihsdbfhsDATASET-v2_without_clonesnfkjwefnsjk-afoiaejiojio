//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROAD_LENGTH 100
#define NUM_CARS 50
#define MAX_SPEED 10
#define MIN_SPEED 1

struct car {
    int position;
    int speed;
};

int main() {
    srand(time(NULL));

    // Create the road
    int road[ROAD_LENGTH];
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = 0;
    }

    // Create the cars
    struct car cars[NUM_CARS];
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position = rand() % ROAD_LENGTH;
        cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
    }

    // Run the simulation
    int time = 0;
    while (time < 100) {
        // Update the car positions
        for (int i = 0; i < NUM_CARS; i++) {
            cars[i].position = (cars[i].position + cars[i].speed) % ROAD_LENGTH;
        }

        // Check for collisions
        for (int i = 0; i < NUM_CARS; i++) {
            for (int j = i + 1; j < NUM_CARS; j++) {
                if (cars[i].position == cars[j].position) {
                    cars[i].speed = 0;
                    cars[j].speed = 0;
                }
            }
        }

        // Print the road
        for (int i = 0; i < ROAD_LENGTH; i++) {
            int num_cars = 0;
            for (int j = 0; j < NUM_CARS; j++) {
                if (cars[j].position == i) {
                    num_cars++;
                }
            }
            printf("%d", num_cars);
        }
        printf("\n");

        // Increment the time
        time++;
    }

    return 0;
}