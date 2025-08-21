//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the dimensions of the grid
#define GRID_WIDTH 100
#define GRID_HEIGHT 100

// Define the maximum number of cars that can be on the grid at any time
#define MAX_NUM_CARS 100

// Define the maximum speed of a car
#define MAX_SPEED 5

// Define the probability of a car turning left or right at an intersection
#define TURN_PROBABILITY 0.5

// Create a struct to represent a car
typedef struct car {
    int x;
    int y;
    int speed;
    int direction;
} car;

// Create a grid of cells to represent the road network
char grid[GRID_WIDTH][GRID_HEIGHT];

// Create an array of cars
car cars[MAX_NUM_CARS];

// Initialize the grid
void init_grid() {
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            grid[i][j] = ' ';
        }
    }
}

// Initialize the cars
void init_cars() {
    for (int i = 0; i < MAX_NUM_CARS; i++) {
        cars[i].x = rand() % GRID_WIDTH;
        cars[i].y = rand() % GRID_HEIGHT;
        cars[i].speed = rand() % MAX_SPEED + 1;
        cars[i].direction = rand() % 4;
    }
}

// Draw the grid
void draw_grid() {
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

// Update the positions of the cars
void update_cars() {
    for (int i = 0; i < MAX_NUM_CARS; i++) {
        // Move the car forward
        switch (cars[i].direction) {
            case 0: // North
                cars[i].y -= cars[i].speed;
                break;
            case 1: // East
                cars[i].x += cars[i].speed;
                break;
            case 2: // South
                cars[i].y += cars[i].speed;
                break;
            case 3: // West
                cars[i].x -= cars[i].speed;
                break;
        }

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
        if (grid[cars[i].x][cars[i].y] == '+') {
            // Choose a new direction for the car
            if (rand() % 100 < TURN_PROBABILITY * 100) {
                cars[i].direction = (cars[i].direction + 1) % 4;
            }
        }
    }
}

// Draw the cars on the grid
void draw_cars() {
    for (int i = 0; i < MAX_NUM_CARS; i++) {
        grid[cars[i].x][cars[i].y] = 'X';
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the grid and cars
    init_grid();
    init_cars();

    // Run the simulation for a number of time steps
    for (int i = 0; i < 1000; i++) {
        // Update the positions of the cars
        update_cars();

        // Draw the grid
        draw_grid();

        // Draw the cars
        draw_cars();

        // Sleep for a short period of time
        usleep(100000);
    }

    return 0;
}