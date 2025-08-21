//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 100

typedef struct {
  float temperature;
  float humidity;
  float wind_speed;
  float wind_direction;
} weather_data;

weather_data grid[GRID_SIZE][GRID_SIZE];

void init_grid() {
  srand(time(NULL));
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j].temperature = (float)rand() / RAND_MAX * 100;
      grid[i][j].humidity = (float)rand() / RAND_MAX * 100;
      grid[i][j].wind_speed = (float)rand() / RAND_MAX * 100;
      grid[i][j].wind_direction = (float)rand() / RAND_MAX * 360;
    }
  }
}

void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%f %f %f %f\n", grid[i][j].temperature, grid[i][j].humidity, grid[i][j].wind_speed, grid[i][j].wind_direction);
    }
  }
}

void update_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      // Update temperature
      grid[i][j].temperature += (float)rand() / RAND_MAX * 10 - 5;

      // Update humidity
      grid[i][j].humidity += (float)rand() / RAND_MAX * 10 - 5;

      // Update wind speed
      grid[i][j].wind_speed += (float)rand() / RAND_MAX * 10 - 5;

      // Update wind direction
      grid[i][j].wind_direction += (float)rand() / RAND_MAX * 30 - 15;
    }
  }
}

int main() {
  init_grid();
  print_grid();
  update_grid();
  print_grid();
  return 0;
}