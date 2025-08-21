//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>

// Global variables
int grid_size = 10;  // Size of the traffic grid
int num_cars = 20;  // Number of cars in the grid
int max_speed = 5;  // Maximum speed of a car
int max_spawn_rate = 10;  // Maximum number of cars that can spawn per second
int spawn_interval = 1000000;  // Time between car spawns (in microseconds)

// Car properties
typedef struct car {
    int x;
    int y;
    int speed;
    int direction;  // 0: up, 1: right, 2: down, 3: left
} Car;

// Grid properties
typedef struct grid {
    Car cars[100];
    int num_cars;
} Grid;

// Function prototypes
void init_grid(Grid *grid);
void update_grid(Grid *grid);
void draw_grid(Grid *grid);
void spawn_car(Grid *grid);

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Create the grid
    Grid grid;
    init_grid(&grid);

    // Main game loop
    while (1) {
        // Update the grid
        update_grid(&grid);

        // Draw the grid
        draw_grid(&grid);

        // Check for user input
        if (getchar() == 'q') {
            break;
        }
    }

    return 0;
}

void init_grid(Grid *grid) {
    // Initialize the grid to empty
    memset(grid->cars, 0, sizeof(grid->cars));
    grid->num_cars = 0;

    // Spawn some initial cars
    for (int i = 0; i < num_cars; i++) {
        spawn_car(grid);
    }
}

void update_grid(Grid *grid) {
    // Update the position of each car
    for (int i = 0; i < grid->num_cars; i++) {
        Car *car = &grid->cars[i];

        // Move the car in its current direction
        switch (car->direction) {
            case 0:  // up
                car->y--;
                break;
            case 1:  // right
                car->x++;
                break;
            case 2:  // down
                car->y++;
                break;
            case 3:  // left
                car->x--;
                break;
        }

        // Check if the car has reached the edge of the grid
        if (car->x < 0 || car->x >= grid_size || car->y < 0 || car->y >= grid_size) {
            // Remove the car from the grid
            grid->num_cars--;
            grid->cars[i] = grid->cars[grid->num_cars];
            i--;
        }
    }

    // Spawn a new car if there are fewer than the maximum number of cars in the grid
    if (grid->num_cars < num_cars) {
        spawn_car(grid);
    }
}

void draw_grid(Grid *grid) {
    // Clear the screen
    system("clear");

    // Draw the grid
    for (int y = 0; y < grid_size; y++) {
        for (int x = 0; x < grid_size; x++) {
            // Draw a car if there is one at this position
            Car *car = &grid->cars[y * grid_size + x];
            if (car->speed > 0) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void spawn_car(Grid *grid) {
    // Choose a random starting position and direction for the car
    int x = rand() % grid_size;
    int y = rand() % grid_size;
    int direction = rand() % 4;

    // Create the car
    Car car = {x, y, rand() % max_speed, direction};

    // Add the car to the grid
    grid->cars[grid->num_cars++] = car;
}