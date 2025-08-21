//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARS 100
#define ROAD_LENGTH 1000
#define MAX_SPEED 100

typedef struct {
    int position;
    int speed;
} Car;

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the cars
    Car cars[NUM_CARS];
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position = rand() % ROAD_LENGTH;
        cars[i].speed = rand() % MAX_SPEED;
    }

    // Run the simulation
    for (int t = 0; t < 1000; t++) {
        // Update the positions of the cars
        for (int i = 0; i < NUM_CARS; i++) {
            cars[i].position += cars[i].speed;

            // Wrap around the road if necessary
            if (cars[i].position >= ROAD_LENGTH) {
                cars[i].position -= ROAD_LENGTH;
            }
        }

        // Check for collisions
        for (int i = 0; i < NUM_CARS; i++) {
            for (int j = i + 1; j < NUM_CARS; j++) {
                if (cars[i].position == cars[j].position) {
                    // Collision!
                    cars[i].speed = 0;
                    cars[j].speed = 0;
                }
            }
        }

        // Print the state of the simulation
        printf("Time: %d\n", t);
        for (int i = 0; i < NUM_CARS; i++) {
            printf("Car %d: position %d, speed %d\n", i, cars[i].position, cars[i].speed);
        }
        printf("\n");
    }

    return 0;
}