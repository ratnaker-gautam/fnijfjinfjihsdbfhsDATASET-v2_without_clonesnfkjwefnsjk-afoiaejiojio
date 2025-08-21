//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
#define SUNNY 1
#define CLOUDY 2
#define RAINY 3
#define STORMY 4

// Define the temperature range
#define MIN_TEMP 0
#define MAX_TEMP 40

// Define the wind speed range
#define MIN_WIND 0
#define MAX_WIND 10

// Generate a random number between min and max
int rand_range(int min, int max) {
  return rand() % (max - min + 1) + min;
}

// Generate a random weather condition
int rand_weather() {
  return rand_range(SUNNY, STORMY);
}

// Generate a random temperature
int rand_temp() {
  return rand_range(MIN_TEMP, MAX_TEMP);
}

// Generate a random wind speed
int rand_wind() {
  return rand_range(MIN_WIND, MAX_WIND);
}

// Print the weather forecast
void print_weather(int weather, int temp, int wind) {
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

  printf(" with a temperature of %d degrees Celsius and a wind speed of %d km/h.\n", temp, wind);
}

// Main function
int main() {
  // Initialize the random seed
  srand(time(NULL));

  // Generate a random weather forecast
  int weather = rand_weather();
  int temp = rand_temp();
  int wind = rand_wind();

  // Print the weather forecast
  print_weather(weather, temp, wind);

  return 0;
}