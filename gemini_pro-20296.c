//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the grid
#define GRID_SIZE 10

// Define the number of cars
#define NUM_CARS 10

// Define the maximum speed of a car
#define MAX_SPEED 5

typedef struct {
    int x;
    int y;
    int speed;
} car;

// Initialize the grid
int grid[GRID_SIZE][GRID_SIZE];

// Initialize the cars
car cars[NUM_CARS];

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = 0;
        }
    }

    // Initialize the cars
    for (int i = 0; i < NUM_CARS; i++) {
        // Set the car's position
        cars[i].x = rand() % GRID_SIZE;
        cars[i].y = rand() % GRID_SIZE;

        // Set the car's speed
        cars[i].speed = rand() % MAX_SPEED + 1;
    }

    // Main loop
    while (1) {
        // Update the grid
        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {
                grid[i][j] = 0;
            }
        }

        // Update the cars
        for (int i = 0; i < NUM_CARS; i++) {
            // Move the car forward
            cars[i].x += cars[i].speed;
            cars[i].y += cars[i].speed;

            // Wrap the car around the grid
            if (cars[i].x >= GRID_SIZE) {
                cars[i].x -= GRID_SIZE;
            }
            if (cars[i].x < 0) {
                cars[i].x += GRID_SIZE;
            }
            if (cars[i].y >= GRID_SIZE) {
                cars[i].y -= GRID_SIZE;
            }
            if (cars[i].y < 0) {
                cars[i].y += GRID_SIZE;
            }

            // Check for collisions
            for (int j = 0; j < NUM_CARS; j++) {
                if (i != j && cars[i].x == cars[j].x && cars[i].y == cars[j].y) {
                    // Collision!
                    cars[i].speed = 0;
                    cars[j].speed = 0;
                }
            }

            // Update the grid
            grid[cars[i].x][cars[i].y] = 1;
        }

        // Print the grid
        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {
                printf("%d ", grid[i][j]);
            }
            printf("\n");
        }

        // Sleep for a bit
        usleep(100000);
    }

    return 0;
}