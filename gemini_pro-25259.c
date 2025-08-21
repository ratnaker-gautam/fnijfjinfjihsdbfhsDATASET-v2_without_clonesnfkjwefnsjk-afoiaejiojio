//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
typedef enum {
  SUNNY,
  CLOUDY,
  RAINY,
  STORMY
} weather_condition;

// Define the weather simulation parameters
#define SIMULATION_LENGTH 1000
#define WEATHER_CHANGE_PROBABILITY 0.1

// Generate a random weather condition
weather_condition generate_weather_condition() {
  int random_number = rand() % 100;
  if (random_number < 25) {
    return SUNNY;
  } else if (random_number < 50) {
    return CLOUDY;
  } else if (random_number < 75) {
    return RAINY;
  } else {
    return STORMY;
  }
}

// Simulate the weather
void simulate_weather() {
  // Initialize the weather condition
  weather_condition weather = SUNNY;

  // Simulate the weather for the specified number of days
  for (int day = 0; day < SIMULATION_LENGTH; day++) {
    // Print the current weather condition
    switch (weather) {
      case SUNNY:
        printf("The weather is sunny.\n");
        break;
      case CLOUDY:
        printf("The weather is cloudy.\n");
        break;
      case RAINY:
        printf("The weather is rainy.\n");
        break;
      case STORMY:
        printf("The weather is stormy.\n");
        break;
    }

    // Check if the weather should change
    if (rand() % 100 < WEATHER_CHANGE_PROBABILITY) {
      // Change the weather condition
      weather = generate_weather_condition();
    }
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Simulate the weather
  simulate_weather();

  return 0;
}