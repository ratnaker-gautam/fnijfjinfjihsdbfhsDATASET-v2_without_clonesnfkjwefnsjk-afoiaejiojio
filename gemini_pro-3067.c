//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
typedef enum {
  SUNNY,
  CLOUDY,
  RAINY,
  STORMY
} weather_condition_t;

// Define the weather simulation parameters
typedef struct {
  double temperature;  // in degrees Celsius
  double humidity;     // as a percentage
  double wind_speed;   // in meters per second
  weather_condition_t condition;  // the current weather condition
} weather_params_t;

// Initialize the weather simulation parameters
weather_params_t init_weather_params() {
  weather_params_t params;

  // Set the initial temperature to a random value between 0 and 30 degrees Celsius
  params.temperature = (double)rand() / RAND_MAX * 30;

  // Set the initial humidity to a random value between 0 and 100%
  params.humidity = (double)rand() / RAND_MAX * 100;

  // Set the initial wind speed to a random value between 0 and 10 meters per second
  params.wind_speed = (double)rand() / RAND_MAX * 10;

  // Set the initial weather condition to sunny
  params.condition = SUNNY;

  return params;
}

// Update the weather simulation parameters
void update_weather_params(weather_params_t *params) {
  // Update the temperature based on the current weather condition
  switch (params->condition) {
    case SUNNY:
      params->temperature += 1;
      break;
    case CLOUDY:
      params->temperature -= 1;
      break;
    case RAINY:
      params->temperature -= 2;
      break;
    case STORMY:
      params->temperature -= 3;
      break;
  }

  // Update the humidity based on the current weather condition
  switch (params->condition) {
    case SUNNY:
      params->humidity -= 1;
      break;
    case CLOUDY:
      params->humidity += 1;
      break;
    case RAINY:
      params->humidity += 2;
      break;
    case STORMY:
      params->humidity += 3;
      break;
  }

  // Update the wind speed based on the current weather condition
  switch (params->condition) {
    case SUNNY:
      params->wind_speed -= 1;
      break;
    case CLOUDY:
      params->wind_speed -= 2;
      break;
    case RAINY:
      params->wind_speed -= 3;
      break;
    case STORMY:
      params->wind_speed -= 4;
      break;
  }

  // Update the weather condition based on the current parameters
  if (params->temperature < 0) {
    params->condition = STORMY;
  } else if (params->humidity > 80) {
    params->condition = RAINY;
  } else if (params->wind_speed > 10) {
    params->condition = CLOUDY;
  } else {
    params->condition = SUNNY;
  }
}

// Print the weather simulation parameters
void print_weather_params(weather_params_t *params) {
  printf("Temperature: %.1f degrees Celsius\n", params->temperature);
  printf("Humidity: %.1f%%\n", params->humidity);
  printf("Wind speed: %.1f meters per second\n", params->wind_speed);

  switch (params->condition) {
    case SUNNY:
      printf("Condition: Sunny\n");
      break;
    case CLOUDY:
      printf("Condition: Cloudy\n");
      break;
    case RAINY:
      printf("Condition: Rainy\n");
      break;
    case STORMY:
      printf("Condition: Stormy\n");
      break;
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the weather simulation parameters
  weather_params_t params = init_weather_params();

  // Print the initial weather simulation parameters
  printf("Initial weather conditions:\n");
  print_weather_params(&params);

  // Update the weather simulation parameters 10 times
  for (int i = 0; i < 10; i++) {
    update_weather_params(&params);

    // Print the updated weather simulation parameters
    printf("\nUpdated weather conditions (after %d time steps):\n", i + 1);
    print_weather_params(&params);
  }

  return 0;
}