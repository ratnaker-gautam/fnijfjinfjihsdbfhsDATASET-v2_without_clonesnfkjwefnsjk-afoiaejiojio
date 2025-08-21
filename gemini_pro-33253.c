//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather types
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define STORMY 3

// Define the temperature range
#define MIN_TEMP 0
#define MAX_TEMP 40

// Define the recursion depth
#define MAX_DEPTH 10

// Generate a random weather type
int get_weather() {
  return rand() % 4;
}

// Generate a random temperature
int get_temperature() {
  return rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
}

// Print the weather forecast
void print_forecast(int depth, int weather, int temperature) {
  // Base case: recursion depth reached
  if (depth == MAX_DEPTH) {
    return;
  }

  // Recursively generate the next day's forecast
  int next_weather = get_weather();
  int next_temperature = get_temperature();

  // Print the current day's forecast
  printf("Day %d: ", depth + 1);
  switch (weather) {
    case SUNNY:
      printf("Sunny");
      break;
    case CLOUDY:
      printf("Cloudy");
      break;
    case RAINY:
      printf("Rainy");
      break;
    case STORMY:
      printf("Stormy");
      break;
  }
  printf(", %d degrees Celsius\n", temperature);

  // Recursively call the function to generate the next day's forecast
  print_forecast(depth + 1, next_weather, next_temperature);
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate the initial weather forecast
  int initial_weather = get_weather();
  int initial_temperature = get_temperature();

  // Print the weather forecast
  print_forecast(0, initial_weather, initial_temperature);

  return 0;
}