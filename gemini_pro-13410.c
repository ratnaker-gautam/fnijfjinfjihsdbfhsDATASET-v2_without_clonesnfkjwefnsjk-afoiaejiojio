//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: post-apocalyptic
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

// Define the structure of a car
typedef struct {
    int x;
    int y;
    int speed;
    int direction;
} Car;

// Create the grid
int grid[GRID_SIZE][GRID_SIZE];

// Create the cars
Car cars[NUM_CARS];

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
        cars[i].speed = rand() % MAX_SPEED + 1;
        cars[i].direction = rand() % 4;
    }
}

// Move a car
void move_car(Car *car) {
    // Get the car's current position
    int x = car->x;
    int y = car->y;

    // Get the car's speed and direction
    int speed = car->speed;
    int direction = car->direction;

    // Move the car in the specified direction
    switch (direction) {
        case 0:  // North
            y -= speed;
            break;
        case 1:  // East
            x += speed;
            break;
        case 2:  // South
            y += speed;
            break;
        case 3:  // West
            x -= speed;
            break;
    }

    // Wrap the car around the grid if it goes off the edge
    if (x < 0) {
        x = GRID_SIZE - 1;
    } else if (x >= GRID_SIZE) {
        x = 0;
    }
    if (y < 0) {
        y = GRID_SIZE - 1;
    } else if (y >= GRID_SIZE) {
        y = 0;
    }

    // Update the car's position
    car->x = x;
    car->y = y;
}

// Update the grid
void update_grid() {
    // Clear the grid
    init_grid();

    // Place the cars on the grid
    for (int i = 0; i < NUM_CARS; i++) {
        grid[cars[i].x][cars[i].y] = 1;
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

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the grid and cars
    init_grid();
    init_cars();

    // Run the simulation
    for (int i = 0; i < 100; i++) {
        // Move the cars
        for (int j = 0; j < NUM_CARS; j++) {
            if (rand() < MOVE_PROBABILITY) {
                move_car(&cars[j]);
            }
        }

        // Update the grid
        update_grid();

        // Print the grid
        print_grid();
    }

    return 0;
}