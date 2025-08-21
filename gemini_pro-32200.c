//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// The size of the weather grid
#define GRID_SIZE 10

// The number of days to simulate
#define NUM_DAYS 100

// The minimum and maximum temperature
#define MIN_TEMP 0
#define MAX_TEMP 100

// The minimum and maximum humidity
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

// The minimum and maximum wind speed
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 100

// The minimum and maximum precipitation
#define MIN_PRECIPITATION 0
#define MAX_PRECIPITATION 100

// The probability of a rain event
#define RAIN_PROBABILITY 0.1

// The probability of a snow event
#define SNOW_PROBABILITY 0.05

// The probability of a thunderstorm event
#define THUNDERSTORM_PROBABILITY 0.01

// The probability of a tornado event
#define TORNADO_PROBABILITY 0.001

// The probability of a hurricane event
#define HURRICANE_PROBABILITY 0.0001

// The weather grid
int weather_grid[GRID_SIZE][GRID_SIZE];

// The main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the weather grid
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      weather_grid[i][j] = 0;
    }
  }

  // Simulate the weather for NUM_DAYS days
  for (int day = 0; day < NUM_DAYS; day++) {
    // Update the weather grid
    for (int i = 0; i < GRID_SIZE; i++) {
      for (int j = 0; j < GRID_SIZE; j++) {
        // Get the current weather at this location
        int current_weather = weather_grid[i][j];

        // Determine the new weather at this location
        int new_weather = current_weather;
        if (rand() % 100 < RAIN_PROBABILITY) {
          new_weather = 1;
        } else if (rand() % 100 < SNOW_PROBABILITY) {
          new_weather = 2;
        } else if (rand() % 100 < THUNDERSTORM_PROBABILITY) {
          new_weather = 3;
        } else if (rand() % 100 < TORNADO_PROBABILITY) {
          new_weather = 4;
        } else if (rand() % 100 < HURRICANE_PROBABILITY) {
          new_weather = 5;
        }

        // Update the weather grid
        weather_grid[i][j] = new_weather;
      }
    }

    // Print the weather grid
    for (int i = 0; i < GRID_SIZE; i++) {
      for (int j = 0; j < GRID_SIZE; j++) {
        printf("%d ", weather_grid[i][j]);
      }
      printf("\n");
    }

    // Sleep for 1 second
    sleep(1);
  }

  return 0;
}