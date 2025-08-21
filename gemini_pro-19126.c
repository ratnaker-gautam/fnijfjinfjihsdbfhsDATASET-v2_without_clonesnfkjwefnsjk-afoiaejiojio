//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: unmistakable
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the grid
#define GRID_WIDTH 10
#define GRID_HEIGHT 10

// Define the maximum number of cars that can be on the grid at any time
#define MAX_CARS 100

// Define the probability that a car will turn left or right at an intersection
#define TURN_PROBABILITY 0.5

// Define the maximum speed of a car
#define MAX_SPEED 10

// Define the minimum speed of a car
#define MIN_SPEED 1

// Define the structure of a car
typedef struct car {
    int x;
    int y;
    int speed;
    bool turning_left;
    bool turning_right;
} car;

// Create a grid of cells
int grid[GRID_WIDTH][GRID_HEIGHT];

// Create an array of cars
car cars[MAX_CARS];

// Initialize the grid
void init_grid() {
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            grid[i][j] = 0;
        }
    }
}

// Initialize the cars
void init_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].x = rand() % GRID_WIDTH;
        cars[i].y = rand() % GRID_HEIGHT;
        cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED) + MIN_SPEED;
        cars[i].turning_left = false;
        cars[i].turning_right = false;
    }
}

// Draw the grid
void draw_grid() {
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            if (grid[i][j] == 0) {
                printf(" ");
            } else {
                printf("C");
            }
        }
        printf("\n");
    }
}

// Update the grid
void update_grid() {
    // Clear the grid
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            grid[i][j] = 0;
        }
    }

    // Place the cars on the grid
    for (int i = 0; i < MAX_CARS; i++) {
        grid[cars[i].x][cars[i].y] = 1;
    }
}

// Update the cars
void update_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        // Move the car forward
        cars[i].x += cars[i].speed;
        cars[i].y += cars[i].speed;

        // Wrap the car around the grid if it goes off the edge
        if (cars[i].x < 0) {
            cars[i].x = GRID_WIDTH - 1;
        } else if (cars[i].x >= GRID_WIDTH) {
            cars[i].x = 0;
        }
        if (cars[i].y < 0) {
            cars[i].y = GRID_HEIGHT - 1;
        } else if (cars[i].y >= GRID_HEIGHT) {
            cars[i].y = 0;
        }

        // Check if the car is at an intersection
        if (grid[cars[i].x][cars[i].y] == 1) {
            // Choose a random direction to turn
            if (rand() % 2 == 0) {
                cars[i].turning_left = true;
            } else {
                cars[i].turning_right = true;
            }
        }

        // Turn the car
        if (cars[i].turning_left) {
            cars[i].x -= cars[i].speed;
            cars[i].turning_left = false;
        } else if (cars[i].turning_right) {
            cars[i].x += cars[i].speed;
            cars[i].turning_right = false;
        }
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the grid
    init_grid();

    // Initialize the cars
    init_cars();

    // Draw the grid
    draw_grid();

    // Update the grid and cars until the user presses a key
    while (1) {
        // Update the grid
        update_grid();

        // Update the cars
        update_cars();

        // Draw the grid
        draw_grid();
    }

    return 0;
}