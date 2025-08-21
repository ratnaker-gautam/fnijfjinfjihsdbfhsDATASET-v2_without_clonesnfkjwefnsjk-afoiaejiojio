//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROAD_LENGTH 100
#define NUM_CARS 10
#define MAX_SPEED 10

typedef struct car {
    int position;
    int speed;
} car;

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create an array of cars
    car cars[NUM_CARS];

    // Initialize the cars
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position = rand() % ROAD_LENGTH;
        cars[i].speed = rand() % MAX_SPEED + 1;
    }

    // Start the simulation
    int time = 0;
    while (time < 1000) {
        // Update the cars' positions
        for (int i = 0; i < NUM_CARS; i++) {
            cars[i].position += cars[i].speed;

            // Wrap around the cars if they reach the end of the road
            if (cars[i].position >= ROAD_LENGTH) {
                cars[i].position -= ROAD_LENGTH;
            }
        }

        // Check for collisions
        for (int i = 0; i < NUM_CARS; i++) {
            for (int j = i + 1; j < NUM_CARS; j++) {
                if (cars[i].position == cars[j].position) {
                    // There has been a collision
                    printf("Collision at time %d!\n", time);

                    // Stop the simulation
                    time = 1000;
                    break;
                }
            }
        }

        // Increment the time
        time++;
    }

    // Print the final positions of the cars
    for (int i = 0; i < NUM_CARS; i++) {
        printf("Car %d: position = %d\n", i, cars[i].position);
    }

    return 0;
}