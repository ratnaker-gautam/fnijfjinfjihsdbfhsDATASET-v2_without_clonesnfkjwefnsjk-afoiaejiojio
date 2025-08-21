//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of cars that can be simulated
#define MAX_CARS 100

// Define the maximum speed that a car can travel
#define MAX_SPEED 10

// Define the probability that a car will change lanes
#define LANE_CHANGE_PROBABILITY 0.1

// Define the probability that a car will brake
#define BRAKE_PROBABILITY 0.05

// Define the length of the simulation in seconds
#define SIMULATION_LENGTH 100

// Define the number of lanes in the simulation
#define NUM_LANES 3

// Define the size of the simulation grid
#define GRID_SIZE 100

// Define the data structure for a car
typedef struct {
  int x; // The x-coordinate of the car
  int y; // The y-coordinate of the car
  int speed; // The speed of the car
  int lane; // The lane that the car is in
} Car;

// Define the data structure for the simulation grid
typedef struct {
  Car cars[MAX_CARS]; // The array of cars
  int num_cars; // The number of cars in the simulation
} Grid;

// Initialize the simulation grid
void init_grid(Grid *grid) {
  grid->num_cars = 0;
  for (int i = 0; i < MAX_CARS; i++) {
    grid->cars[i].x = rand() % GRID_SIZE;
    grid->cars[i].y = rand() % GRID_SIZE;
    grid->cars[i].speed = rand() % MAX_SPEED;
    grid->cars[i].lane = rand() % NUM_LANES;
  }
}

// Update the simulation grid
void update_grid(Grid *grid) {
  // Update the position of each car
  for (int i = 0; i < grid->num_cars; i++) {
    grid->cars[i].x += grid->cars[i].speed;
    grid->cars[i].y += grid->cars[i].speed;

    // Wrap the car around to the other side of the grid if it goes off the edge
    if (grid->cars[i].x < 0) {
      grid->cars[i].x += GRID_SIZE;
    } else if (grid->cars[i].x >= GRID_SIZE) {
      grid->cars[i].x -= GRID_SIZE;
    }
    if (grid->cars[i].y < 0) {
      grid->cars[i].y += GRID_SIZE;
    } else if (grid->cars[i].y >= GRID_SIZE) {
      grid->cars[i].y -= GRID_SIZE;
    }

    // Check if the car has changed lanes
    if (rand() % 100 < LANE_CHANGE_PROBABILITY) {
      grid->cars[i].lane = rand() % NUM_LANES;
    }

    // Check if the car has braked
    if (rand() % 100 < BRAKE_PROBABILITY) {
      grid->cars[i].speed -= 1;
      if (grid->cars[i].speed < 0) {
        grid->cars[i].speed = 0;
      }
    }
  }
}

// Draw the simulation grid
void draw_grid(Grid *grid) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      int num_cars = 0;
      for (int k = 0; k < grid->num_cars; k++) {
        if (grid->cars[k].x == i && grid->cars[k].y == j) {
          num_cars++;
        }
      }
      printf("%d ", num_cars);
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the simulation grid
  Grid grid;
  init_grid(&grid);

  // Update the simulation grid
  for (int i = 0; i < SIMULATION_LENGTH; i++) {
    update_grid(&grid);
  }

  // Draw the simulation grid
  draw_grid(&grid);

  return 0;
}