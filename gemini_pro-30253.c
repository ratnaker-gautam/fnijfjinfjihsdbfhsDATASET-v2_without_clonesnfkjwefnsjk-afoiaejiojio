//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: mathematical
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the grid
#define GRID_SIZE 100

// Define the number of iterations
#define NUM_ITERATIONS 1000

// Define the probability of rain
#define RAIN_PROBABILITY 0.3

// Define the minimum and maximum temperature
#define MIN_TEMP -10
#define MAX_TEMP 40

// Define the minimum and maximum humidity
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

// Structure to store the weather data
typedef struct {
  double temperature;
  double humidity;
  double rain;
} weather_data;

// Function to generate a random number between 0 and 1
double rand01() {
  return (double)rand() / (double)RAND_MAX;
}

// Function to initialize the weather data
weather_data initialize_weather_data() {
  weather_data data;
  data.temperature = MIN_TEMP + rand01() * (MAX_TEMP - MIN_TEMP);
  data.humidity = MIN_HUMIDITY + rand01() * (MAX_HUMIDITY - MIN_HUMIDITY);
  data.rain = 0;
  return data;
}

// Function to update the weather data
weather_data update_weather_data(weather_data data) {
  // Update the temperature
  data.temperature += 0.1 * (rand01() - 0.5);

  // Update the humidity
  data.humidity += 0.1 * (rand01() - 0.5);

  // Update the rain
  if (rand01() < RAIN_PROBABILITY) {
    data.rain += 0.1 * (rand01() - 0.5);
  }

  // Return the updated data
  return data;
}

// Function to print the weather data
void print_weather_data(weather_data data) {
  printf("Temperature: %.2f\n", data.temperature);
  printf("Humidity: %.2f\n", data.humidity);
  printf("Rain: %.2f\n", data.rain);
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create a grid of weather data
  weather_data grid[GRID_SIZE][GRID_SIZE];
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = initialize_weather_data();
    }
  }

  // Update the weather data for each iteration
  for (int k = 0; k < NUM_ITERATIONS; k++) {
    for (int i = 0; i < GRID_SIZE; i++) {
      for (int j = 0; j < GRID_SIZE; j++) {
        grid[i][j] = update_weather_data(grid[i][j]);
      }
    }
  }

  // Print the weather data
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      print_weather_data(grid[i][j]);
      printf("\n");
    }
  }

  return 0;
}