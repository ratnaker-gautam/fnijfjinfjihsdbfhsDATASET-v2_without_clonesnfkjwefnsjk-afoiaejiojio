//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid size
#define GRID_SIZE 100

// Define the number of cars
#define NUM_CARS 1000

// Define the maximum speed of a car
#define MAX_SPEED 10

// Define the probability of a car turning left or right
#define TURN_PROBABILITY 0.1

// Define the simulation time
#define SIMULATION_TIME 1000

// Create the grid
int grid[GRID_SIZE][GRID_SIZE];

// Create the cars
struct car {
    int x;
    int y;
    int speed;
    int direction;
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
        // Set the car's position
        cars[i].x = rand() % GRID_SIZE;
        cars[i].y = rand() % GRID_SIZE;

        // Set the car's speed
        cars[i].speed = rand() % MAX_SPEED + 1;

        // Set the car's direction
        cars[i].direction = rand() % 4;
    }
}

// Update the grid
void update_grid() {
    for (int i = 0; i < NUM_CARS; i++) {
        // Get the car's current position
        int x = cars[i].x;
        int y = cars[i].y;

        // Clear the car's current position
        grid[x][y] = 0;

        // Update the car's position
        switch (cars[i].direction) {
            case 0: // North
                cars[i].y--;
                break;
            case 1: // East
                cars[i].x++;
                break;
            case 2: // South
                cars[i].y++;
                break;
            case 3: // West
                cars[i].x--;
                break;
        }

        // Wrap the car around if it goes off the edge of the grid
        if (cars[i].x < 0) {
            cars[i].x = GRID_SIZE - 1;
        } else if (cars[i].x >= GRID_SIZE) {
            cars[i].x = 0;
        }

        if (cars[i].y < 0) {
            cars[i].y = GRID_SIZE - 1;
        } else if (cars[i].y >= GRID_SIZE) {
            cars[i].y = 0;
        }

        // Set the car's new position
        grid[cars[i].x][cars[i].y] = 1;
    }
}

// Update the cars
void update_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        // Get the car's current position
        int x = cars[i].x;
        int y = cars[i].y;

        // Check if the car is at an intersection
        if (grid[x][y] == 1) {
            // Check if the car is turning left or right
            if (rand() % 100 < TURN_PROBABILITY) {
                // Turn the car left or right
                cars[i].direction = (cars[i].direction + 1) % 4;
            }
        }

        // Update the car's speed
        cars[i].speed = rand() % MAX_SPEED + 1;
    }
}

// Run the simulation
void run_simulation() {
    for (int i = 0; i < SIMULATION_TIME; i++) {
        // Update the grid
        update_grid();

        // Update the cars
        update_cars();
    }
}

// Print the grid
void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the grid
    init_grid();

    // Initialize the cars
    init_cars();

    // Run the simulation
    run_simulation();

    // Print the grid
    print_grid();

    return 0;
}