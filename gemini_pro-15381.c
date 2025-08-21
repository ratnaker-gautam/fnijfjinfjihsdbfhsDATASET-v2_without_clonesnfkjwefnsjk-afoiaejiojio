//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define GRID_WIDTH 100
#define GRID_HEIGHT 100
#define TEMPERATURE_MIN -20
#define TEMPERATURE_MAX 40

// Data structures
typedef struct {
  float temperature;
  float humidity;
  float wind_speed;
  float wind_direction;
} WeatherCell;

// Function prototypes
WeatherCell generate_weather_cell();
void update_weather_cell(WeatherCell *cell);
void print_weather_grid(WeatherCell grid[GRID_WIDTH][GRID_HEIGHT]);

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create a grid of weather cells
  WeatherCell grid[GRID_WIDTH][GRID_HEIGHT];
  for (int i = 0; i < GRID_WIDTH; i++) {
    for (int j = 0; j < GRID_HEIGHT; j++) {
      grid[i][j] = generate_weather_cell();
    }
  }

  // Update the weather grid over time
  for (int t = 0; t < 1000; t++) {
    for (int i = 0; i < GRID_WIDTH; i++) {
      for (int j = 0; j < GRID_HEIGHT; j++) {
        update_weather_cell(&grid[i][j]);
      }
    }

    // Print the weather grid
    print_weather_grid(grid);
  }

  return 0;
}

// Function to generate a random weather cell
WeatherCell generate_weather_cell() {
  WeatherCell cell;
  cell.temperature = (float)rand() / (float)RAND_MAX * (TEMPERATURE_MAX - TEMPERATURE_MIN) + TEMPERATURE_MIN;
  cell.humidity = (float)rand() / (float)RAND_MAX;
  cell.wind_speed = (float)rand() / (float)RAND_MAX * 10;
  cell.wind_direction = (float)rand() / (float)RAND_MAX * 360;
  return cell;
}

// Function to update a weather cell
void update_weather_cell(WeatherCell *cell) {
  // Update the temperature
  cell->temperature += (float)rand() / (float)RAND_MAX * 2 - 1;
  if (cell->temperature < TEMPERATURE_MIN) cell->temperature = TEMPERATURE_MIN;
  if (cell->temperature > TEMPERATURE_MAX) cell->temperature = TEMPERATURE_MAX;

  // Update the humidity
  cell->humidity += (float)rand() / (float)RAND_MAX * 0.2 - 0.1;
  if (cell->humidity < 0) cell->humidity = 0;
  if (cell->humidity > 1) cell->humidity = 1;

  // Update the wind speed
  cell->wind_speed += (float)rand() / (float)RAND_MAX * 2 - 1;
  if (cell->wind_speed < 0) cell->wind_speed = 0;
  if (cell->wind_speed > 10) cell->wind_speed = 10;

  // Update the wind direction
  cell->wind_direction += (float)rand() / (float)RAND_MAX * 360 - 180;
  if (cell->wind_direction < 0) cell->wind_direction += 360;
  if (cell->wind_direction > 360) cell->wind_direction -= 360;
}

// Function to print the weather grid
void print_weather_grid(WeatherCell grid[GRID_WIDTH][GRID_HEIGHT]) {
  for (int i = 0; i < GRID_WIDTH; i++) {
    for (int j = 0; j < GRID_HEIGHT; j++) {
      printf("%f %f %f %f ", grid[i][j].temperature, grid[i][j].humidity, grid[i][j].wind_speed, grid[i][j].wind_direction);
    }
    printf("\n");
  }
}