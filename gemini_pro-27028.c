//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARS 100  // Number of cars in the simulation
#define MAX_SPEED 10  // Maximum speed of a car
#define MIN_SPEED 2   // Minimum speed of a car

// Possible directions a car can move in
typedef enum {
  NORTH,
  EAST,
  SOUTH,
  WEST
} direction_t;

// A car in the simulation
typedef struct {
  int x;            // Current x-coordinate
  int y;            // Current y-coordinate
  direction_t dir;  // Current direction
  int speed;        // Current speed
} car_t;

// Initialize the simulation
void init_sim(car_t *cars) {
  // Set random seed
  srand(time(NULL));

  // Initialize each car
  for (int i = 0; i < NUM_CARS; i++) {
    // Random starting x and y coordinates
    cars[i].x = rand() % 100;
    cars[i].y = rand() % 100;

    // Random starting direction
    cars[i].dir = rand() % 4;

    // Random starting speed
    cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
  }
}

// Update the simulation
void update_sim(car_t *cars) {
  // For each car, move it forward in its current direction
  for (int i = 0; i < NUM_CARS; i++) {
    switch (cars[i].dir) {
      case NORTH:
        cars[i].y += cars[i].speed;
        break;
      case EAST:
        cars[i].x += cars[i].speed;
        break;
      case SOUTH:
        cars[i].y -= cars[i].speed;
        break;
      case WEST:
        cars[i].x -= cars[i].speed;
        break;
    }

    // If a car has reached the edge of the map, wrap it around to the other side
    if (cars[i].x < 0) {
      cars[i].x = 100;
    }
    if (cars[i].x > 100) {
      cars[i].x = 0;
    }
    if (cars[i].y < 0) {
      cars[i].y = 100;
    }
    if (cars[i].y > 100) {
      cars[i].y = 0;
    }
  }
}

// Draw the simulation
void draw_sim(car_t *cars) {
  // Create a 100x100 grid to represent the map
  char grid[100][100];

  // Initialize the grid to empty spaces
  for (int i = 0; i < 100; i++) {
    for (int j = 0; j < 100; j++) {
      grid[i][j] = ' ';
    }
  }

  // Place the cars on the grid
  for (int i = 0; i < NUM_CARS; i++) {
    grid[cars[i].x][cars[i].y] = '#';
  }

  // Print the grid
  for (int i = 0; i < 100; i++) {
    for (int j = 0; j < 100; j++) {
      printf("%c", grid[i][j]);
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Initialize the simulation
  car_t cars[NUM_CARS];
  init_sim(cars);

  // Run the simulation for 100 updates
  for (int i = 0; i < 100; i++) {
    update_sim(cars);
    draw_sim(cars);
    printf("\n");
  }

  return 0;
}