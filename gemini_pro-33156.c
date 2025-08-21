//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid size
#define GRID_SIZE 100

// Define the number of cars
#define NUM_CARS 100

// Define the speed limit
#define SPEED_LIMIT 5

// Create a grid of cells
int grid[GRID_SIZE][GRID_SIZE];

// Create an array of cars
struct car {
    int x;
    int y;
    int speed;
};

struct car cars[NUM_CARS];

// Initialize the grid
void init_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

// Initialize the cars
void init_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].x = rand() % GRID_SIZE;
        cars[i].y = rand() % GRID_SIZE;
        cars[i].speed = rand() % SPEED_LIMIT;
    }
}

// Update the grid
void update_grid() {
    for (int i = 0; i < NUM_CARS; i++) {
        grid[cars[i].x][cars[i].y] = 1;
    }
}

// Update the cars
void update_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        // Get the current cell
        int cell = grid[cars[i].x][cars[i].y];

        // If the cell is empty, move the car forward
        if (cell == 0) {
            cars[i].x += cars[i].speed;
            cars[i].y += cars[i].speed;
        } 
        // If the cell is not empty, stop the car
        else {
            cars[i].speed = 0;
        }

        // Wrap the car around the grid
        if (cars[i].x >= GRID_SIZE) {
            cars[i].x = 0;
        }
        if (cars[i].x < 0) {
            cars[i].x = GRID_SIZE - 1;
        }
        if (cars[i].y >= GRID_SIZE) {
            cars[i].y = 0;
        }
        if (cars[i].y < 0) {
            cars[i].y = GRID_SIZE - 1;
        }
    }
}

// Draw the grid
void draw_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j] == 0) {
                printf(".");
            } else {
                printf("#");
            }
        }
        printf("\n");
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

    // Update the grid
    update_grid();

    // Draw the grid
    draw_grid();

    // Update the cars
    update_cars();

    // Update the grid
    update_grid();

    // Draw the grid
    draw_grid();

    return 0;
}