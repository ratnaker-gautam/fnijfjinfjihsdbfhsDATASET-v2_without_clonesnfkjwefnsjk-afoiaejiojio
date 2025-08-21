//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARS 100
#define SPEED_LIMIT 50

typedef struct {
    int x, y;
    int speed;
    int direction; // 0: north, 1: east, 2: south, 3: west
} car;

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create an array of cars
    car cars[NUM_CARS];

    // Initialize the cars
    for (int i = 0; i < NUM_CARS; i++) {
        // Set the car's initial position
        cars[i].x = rand() % 1000;
        cars[i].y = rand() % 1000;

        // Set the car's initial speed
        cars[i].speed = rand() % SPEED_LIMIT;

        // Set the car's initial direction
        cars[i].direction = rand() % 4;
    }

    // Main simulation loop
    while (1) {
        // Update the cars' positions
        for (int i = 0; i < NUM_CARS; i++) {
            switch (cars[i].direction) {
                case 0: // north
                    cars[i].y += cars[i].speed;
                    break;
                case 1: // east
                    cars[i].x += cars[i].speed;
                    break;
                case 2: // south
                    cars[i].y -= cars[i].speed;
                    break;
                case 3: // west
                    cars[i].x -= cars[i].speed;
                    break;
            }

            // Check if the car has reached the edge of the world
            if (cars[i].x < 0 || cars[i].x > 1000 || cars[i].y < 0 || cars[i].y > 1000) {
                // Wrap the car around to the other side
                if (cars[i].x < 0) {
                    cars[i].x = 1000;
                } else if (cars[i].x > 1000) {
                    cars[i].x = 0;
                }
                if (cars[i].y < 0) {
                    cars[i].y = 1000;
                } else if (cars[i].y > 1000) {
                    cars[i].y = 0;
                }
            }
        }

        // Check for collisions
        for (int i = 0; i < NUM_CARS; i++) {
            for (int j = i + 1; j < NUM_CARS; j++) {
                if (cars[i].x == cars[j].x && cars[i].y == cars[j].y) {
                    // The cars have collided!
                    // Stop the cars
                    cars[i].speed = 0;
                    cars[j].speed = 0;
                    // Change the cars' directions
                    cars[i].direction = rand() % 4;
                    cars[j].direction = rand() % 4;
                }
            }
        }

        // Draw the cars
        for (int i = 0; i < NUM_CARS; i++) {
            printf("Car %d: (%d, %d)\n", i, cars[i].x, cars[i].y);
        }

        // Sleep for a bit
        usleep(100000);
    }

    return 0;
}