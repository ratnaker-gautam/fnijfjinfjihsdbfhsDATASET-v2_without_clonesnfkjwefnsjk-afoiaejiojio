//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_WIDTH 100
#define GRID_HEIGHT 100
#define MAX_TEMPERATURE 100
#define MIN_TEMPERATURE -100

// The grid of temperatures
int grid[GRID_WIDTH][GRID_HEIGHT];

// The current time step
int time_step = 0;

// The time step at which to print the grid
int print_interval = 100;

// The rate at which the temperature changes
float diffusion_rate = 0.1;

// The rate at which the temperature cools
float cooling_rate = 0.01;

// The rate at which the temperature is affected by the sun
float sun_rate = 0.05;

// The position of the sun
int sun_x = 50;
int sun_y = 50;

// The radius of the sun
int sun_radius = 10;

// Initialize the grid
void init_grid() {
  for (int i = 0; i < GRID_WIDTH; i++) {
    for (int j = 0; j < GRID_HEIGHT; j++) {
      grid[i][j] = 0;
    }
  }
}

// Update the grid
void update_grid() {
  // Iterate over the grid
  for (int i = 0; i < GRID_WIDTH; i++) {
    for (int j = 0; j < GRID_HEIGHT; j++) {
      // Calculate the temperature change due to diffusion
      float diffusion_change = 0.0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (i + k >= 0 && i + k < GRID_WIDTH && j + l >= 0 && j + l < GRID_HEIGHT) {
            diffusion_change += (grid[i + k][j + l] - grid[i][j]) * diffusion_rate;
          }
        }
      }

      // Calculate the temperature change due to cooling
      float cooling_change = -grid[i][j] * cooling_rate;

      // Calculate the temperature change due to the sun
      float sun_change = 0.0;
      if ((i - sun_x) * (i - sun_x) + (j - sun_y) * (j - sun_y) <= sun_radius * sun_radius) {
        sun_change = sun_rate;
      }

      // Update the temperature
      grid[i][j] += diffusion_change + cooling_change + sun_change;
    }
  }

  // Increment the time step
  time_step++;
}

// Print the grid
void print_grid() {
  // Print the header
  printf("Time step: %d\n", time_step);

  // Iterate over the grid
  for (int i = 0; i < GRID_WIDTH; i++) {
    for (int j = 0; j < GRID_HEIGHT; j++) {
      // Print the temperature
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

  // Update the grid until the user quits
  while (1) {
    // Update the grid
    update_grid();

    // Print the grid
    if (time_step % print_interval == 0) {
      print_grid();
    }

    // Check if the user has quit
    if (getchar() == 'q') {
      break;
    }
  }

  return 0;
}