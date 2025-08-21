//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the dimensions of the grid
#define GRID_WIDTH 100
#define GRID_HEIGHT 100

// Define the number of cars
#define NUM_CARS 100

// Define the speed of the cars
#define CAR_SPEED 1

// Define the probability of a car turning left or right
#define TURN_PROBABILITY 0.1

// Create the grid
int grid[GRID_WIDTH][GRID_HEIGHT];

// Create the cars
struct car {
  int x;
  int y;
  int direction;
};

struct car cars[NUM_CARS];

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
  for (int i = 0; i < NUM_CARS; i++) {
    // Randomly place the car on the grid
    cars[i].x = rand() % GRID_WIDTH;
    cars[i].y = rand() % GRID_HEIGHT;

    // Randomly choose a direction for the car
    cars[i].direction = rand() % 4;
  }
}

// Move the cars
void move_cars() {
  for (int i = 0; i < NUM_CARS; i++) {
    // Get the current position of the car
    int x = cars[i].x;
    int y = cars[i].y;

    // Get the direction of the car
    int direction = cars[i].direction;

    // Move the car in the given direction
    switch (direction) {
      case 0:  // North
        y--;
        break;
      case 1:  // East
        x++;
        break;
      case 2:  // South
        y++;
        break;
      case 3:  // West
        x--;
        break;
    }

    // Check if the car has reached the edge of the grid
    if (x < 0 || x >= GRID_WIDTH || y < 0 || y >= GRID_HEIGHT) {
      // Wrap the car around to the other side of the grid
      if (x < 0) {
        x = GRID_WIDTH - 1;
      } else if (x >= GRID_WIDTH) {
        x = 0;
      }
      if (y < 0) {
        y = GRID_HEIGHT - 1;
      } else if (y >= GRID_HEIGHT) {
        y = 0;
      }
    }

    // Check if the car is turning left or right
    if (rand() % 100 < TURN_PROBABILITY) {
      // Choose a new direction for the car
      direction = rand() % 4;
    }

    // Update the position and direction of the car
    cars[i].x = x;
    cars[i].y = y;
    cars[i].direction = direction;
  }
}

// Draw the grid
void draw_grid() {
  for (int i = 0; i < GRID_WIDTH; i++) {
    for (int j = 0; j < GRID_HEIGHT; j++) {
      // If there is a car at this position, draw a car
      if (grid[i][j] > 0) {
        printf("X");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Initialize the random seed
  srand(time(NULL));

  // Initialize the grid
  init_grid();

  // Initialize the cars
  init_cars();

  // Move the cars
  for (int i = 0; i < 1000; i++) {
    move_cars();

    // Draw the grid
    draw_grid();
  }

  return 0;
}