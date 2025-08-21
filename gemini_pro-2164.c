//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROAD_LENGTH 100
#define NUM_CARS 100

typedef struct {
    int speed;
    int position;
} car;

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the road
    car road[ROAD_LENGTH];

    // Create the cars
    car cars[NUM_CARS];

    // Initialize the cars
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].speed = rand() % 10 + 1;
        cars[i].position = rand() % ROAD_LENGTH;
    }

    // Simulate the traffic flow
    int time = 0;
    while (time < 100) {
        // Update the positions of the cars
        for (int i = 0; i < NUM_CARS; i++) {
            cars[i].position += cars[i].speed;

            // Check if the car has reached the end of the road
            if (cars[i].position >= ROAD_LENGTH) {
                cars[i].position = 0;
            }
        }

        // Check for collisions
        for (int i = 0; i < NUM_CARS; i++) {
            for (int j = i + 1; j < NUM_CARS; j++) {
                if (cars[i].position == cars[j].position) {
                    // There has been a collision!
                    printf("Collision at time %d between cars %d and %d\n", time, i, j);
                }
            }
        }

        // Increment the time
        time++;
    }

    return 0;
}