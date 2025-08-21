//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather types
#define SUNNY 0
#define CLOUDY 1
#define RAINING 2
#define SNOWING 3

// Define the temperature ranges
#define COLD 0
#define MILD 1
#define WARM 2
#define HOT 3

// Define the wind speeds
#define CALM 0
#define BREEZY 1
#define WINDY 2
#define STORMY 3

// Define the precipitation types
#define NONE 0
#define LIGHT 1
#define MODERATE 2
#define HEAVY 3

// Generate a random weather condition
int generate_weather() {
  // Get a random number between 0 and 3
  int random_number = rand() % 4;

  // Return the weather condition
  return random_number;
}

// Generate a random temperature
int generate_temperature() {
  // Get a random number between 0 and 3
  int random_number = rand() % 4;

  // Return the temperature
  return random_number;
}

// Generate a random wind speed
int generate_wind_speed() {
  // Get a random number between 0 and 3
  int random_number = rand() % 4;

  // Return the wind speed
  return random_number;
}

// Generate a random precipitation type
int generate_precipitation() {
  // Get a random number between 0 and 3
  int random_number = rand() % 4;

  // Return the precipitation type
  return random_number;
}

// Print the weather forecast
void print_weather_forecast(int weather, int temperature, int wind_speed, int precipitation) {
  // Print the weather type
  switch (weather) {
    case SUNNY:
      printf("The weather is sunny.\n");
      break;
    case CLOUDY:
      printf("The weather is cloudy.\n");
      break;
    case RAINING:
      printf("The weather is raining.\n");
      break;
    case SNOWING:
      printf("The weather is snowing.\n");
      break;
  }

  // Print the temperature
  switch (temperature) {
    case COLD:
      printf("The temperature is cold.\n");
      break;
    case MILD:
      printf("The temperature is mild.\n");
      break;
    case WARM:
      printf("The temperature is warm.\n");
      break;
    case HOT:
      printf("The temperature is hot.\n");
      break;
  }

  // Print the wind speed
  switch (wind_speed) {
    case CALM:
      printf("The wind speed is calm.\n");
      break;
    case BREEZY:
      printf("The wind speed is breezy.\n");
      break;
    case WINDY:
      printf("The wind speed is windy.\n");
      break;
    case STORMY:
      printf("The wind speed is stormy.\n");
      break;
  }

  // Print the precipitation type
  switch (precipitation) {
    case NONE:
      printf("There is no precipitation.\n");
      break;
    case LIGHT:
      printf("There is light precipitation.\n");
      break;
    case MODERATE:
      printf("There is moderate precipitation.\n");
      break;
    case HEAVY:
      printf("There is heavy precipitation.\n");
      break;
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random weather condition
  int weather = generate_weather();

  // Generate a random temperature
  int temperature = generate_temperature();

  // Generate a random wind speed
  int wind_speed = generate_wind_speed();

  // Generate a random precipitation type
  int precipitation = generate_precipitation();

  // Print the weather forecast
  print_weather_forecast(weather, temperature, wind_speed, precipitation);

  return 0;
}