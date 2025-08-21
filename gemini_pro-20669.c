//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the grid
#define GRID_SIZE 10

// Define the number of cars
#define NUM_CARS 10

// Define the probability of a car moving
#define MOVE_PROBABILITY 0.5

// Define the maximum speed of a car
#define MAX_SPEED 5

// Define the data structure for a car
typedef struct Car {
    int x;
    int y;
    int speed;
} Car;

// Initialize the grid
int grid[GRID_SIZE][GRID_SIZE];

// Initialize the cars
Car cars[NUM_CARS];

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = 0;
        }
    }

    // Initialize the cars
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].x = rand() % GRID_SIZE;
        cars[i].y = rand() % GRID_SIZE;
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
            // Check if the car should move
            if (rand() % 100 < MOVE_PROBABILITY * 100) {
                // Move the car
                int dx = rand() % 3 - 1;
                int dy = rand() % 3 - 1;

                // Check if the car is staying within the grid
                if (cars[i].x + dx >= 0 && cars[i].x + dx < GRID_SIZE && cars[i].y + dy >= 0 && cars[i].y + dy < GRID_SIZE) {
                    cars[i].x += dx;
                    cars[i].y += dy;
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

        // Sleep for a while
        usleep(100000);
    }

    return 0;
}