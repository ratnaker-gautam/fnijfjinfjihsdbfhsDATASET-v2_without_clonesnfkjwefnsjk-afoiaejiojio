//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LANES 3
#define NUM_CARS 100

typedef struct car {
    int lane;
    int speed;
    int distance;
} Car;

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create the cars
    Car cars[NUM_CARS];
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].lane = rand() % NUM_LANES;
        cars[i].speed = rand() % 5 + 1;
        cars[i].distance = rand() % 100;
    }

    // Simulate the traffic flow
    for (int t = 0; t < 100; t++) {
        // Update the cars' positions
        for (int i = 0; i < NUM_CARS; i++) {
            cars[i].distance += cars[i].speed;

            // Check if the car has reached the end of the road
            if (cars[i].distance >= 100) {
                cars[i].distance = 0;
            }
        }

        // Check for collisions
        for (int i = 0; i < NUM_CARS; i++) {
            for (int j = i + 1; j < NUM_CARS; j++) {
                if (cars[i].lane == cars[j].lane && cars[i].distance == cars[j].distance) {
                    // Collision!
                    printf("Ouch! Collision between cars %d and %d in lane %d at time %d.\n", i, j, cars[i].lane, t);
                }
            }
        }
    }

    return 0;
}