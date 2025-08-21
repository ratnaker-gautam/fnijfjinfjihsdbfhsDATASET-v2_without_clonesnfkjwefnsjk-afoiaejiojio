//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the weather grid
#define GRID_SIZE 10

// Define the different weather types
#define WEATHER_SUNNY 0
#define WEATHER_CLOUDY 1
#define WEATHER_RAINING 2
#define WEATHER_SNOWING 3

// Define the probability of each weather type
#define PROB_SUNNY 0.3
#define PROB_CLOUDY 0.4
#define PROB_RAINING 0.2
#define PROB_SNOWING 0.1

// Create a function to generate a random weather type
int generate_weather() {
  double r = (double)rand() / RAND_MAX;
  if (r < PROB_SUNNY) {
    return WEATHER_SUNNY;
  } else if (r < PROB_SUNNY + PROB_CLOUDY) {
    return WEATHER_CLOUDY;
  } else if (r < PROB_SUNNY + PROB_CLOUDY + PROB_RAINING) {
    return WEATHER_RAINING;
  } else {
    return WEATHER_SNOWING;
  }
}

// Create a function to print the weather grid
void print_weather_grid(int weather_grid[GRID_SIZE][GRID_SIZE]) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      switch (weather_grid[i][j]) {
        case WEATHER_SUNNY:
          printf("S");
          break;
        case WEATHER_CLOUDY:
          printf("C");
          break;
        case WEATHER_RAINING:
          printf("R");
          break;
        case WEATHER_SNOWING:
          printf("S");
          break;
      }
    }
    printf("\n");
  }
}

// Create a function to update the weather grid
void update_weather_grid(int weather_grid[GRID_SIZE][GRID_SIZE]) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      // Get the current weather type
      int current_weather = weather_grid[i][j];

      // Generate a new weather type
      int new_weather = generate_weather();

      // Update the weather grid
      weather_grid[i][j] = new_weather;
    }
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create a weather grid
  int weather_grid[GRID_SIZE][GRID_SIZE];

  // Initialize the weather grid with random weather types
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      weather_grid[i][j] = generate_weather();
    }
  }

  // Print the weather grid
  print_weather_grid(weather_grid);

  // Update the weather grid
  update_weather_grid(weather_grid);

  // Print the updated weather grid
  print_weather_grid(weather_grid);

  return 0;
}