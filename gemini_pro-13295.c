//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINING 2
#define SNOWING 3

// Define weather transition probabilities
#define P_SUNNY_TO_CLOUDY 0.2
#define P_SUNNY_TO_RAINING 0.1
#define P_SUNNY_TO_SNOWING 0.05
#define P_CLOUDY_TO_SUNNY 0.3
#define P_CLOUDY_TO_RAINING 0.4
#define P_CLOUDY_TO_SNOWING 0.1
#define P_RAINING_TO_SUNNY 0.1
#define P_RAINING_TO_CLOUDY 0.3
#define P_RAINING_TO_SNOWING 0.2
#define P_SNOWING_TO_SUNNY 0.05
#define P_SNOWING_TO_CLOUDY 0.2
#define P_SNOWING_TO_RAINING 0.1

// Define temperature ranges for each weather condition
#define SUNNY_TEMP_MIN 10
#define SUNNY_TEMP_MAX 25
#define CLOUDY_TEMP_MIN 5
#define CLOUDY_TEMP_MAX 15
#define RAINING_TEMP_MIN 0
#define RAINING_TEMP_MAX 10
#define SNOWING_TEMP_MIN -5
#define SNOWING_TEMP_MAX 5

// Define wind speed ranges for each weather condition
#define SUNNY_WIND_MIN 0
#define SUNNY_WIND_MAX 10
#define CLOUDY_WIND_MIN 5
#define CLOUDY_WIND_MAX 15
#define RAINING_WIND_MIN 10
#define RAINING_WIND_MAX 20
#define SNOWING_WIND_MIN 15
#define SNOWING_WIND_MAX 25

// Get a random number between 0 and 1
double get_random_number() {
  return (double)rand() / (double)RAND_MAX;
}

// Get a random weather condition
int get_random_weather() {
  double random_number = get_random_number();

  if (random_number < P_SUNNY_TO_CLOUDY) {
    return CLOUDY;
  } else if (random_number < P_SUNNY_TO_RAINING) {
    return RAINING;
  } else if (random_number < P_SUNNY_TO_SNOWING) {
    return SNOWING;
  } else {
    return SUNNY;
  }
}

// Get a random temperature for a given weather condition
int get_random_temperature(int weather) {
  int min_temp, max_temp;

  switch (weather) {
    case SUNNY:
      min_temp = SUNNY_TEMP_MIN;
      max_temp = SUNNY_TEMP_MAX;
      break;
    case CLOUDY:
      min_temp = CLOUDY_TEMP_MIN;
      max_temp = CLOUDY_TEMP_MAX;
      break;
    case RAINING:
      min_temp = RAINING_TEMP_MIN;
      max_temp = RAINING_TEMP_MAX;
      break;
    case SNOWING:
      min_temp = SNOWING_TEMP_MIN;
      max_temp = SNOWING_TEMP_MAX;
      break;
  }

  return min_temp + (rand() % (max_temp - min_temp + 1));
}

// Get a random wind speed for a given weather condition
int get_random_wind_speed(int weather) {
  int min_speed, max_speed;

  switch (weather) {
    case SUNNY:
      min_speed = SUNNY_WIND_MIN;
      max_speed = SUNNY_WIND_MAX;
      break;
    case CLOUDY:
      min_speed = CLOUDY_WIND_MIN;
      max_speed = CLOUDY_WIND_MAX;
      break;
    case RAINING:
      min_speed = RAINING_WIND_MIN;
      max_speed = RAINING_WIND_MAX;
      break;
    case SNOWING:
      min_speed = SNOWING_WIND_MIN;
      max_speed = SNOWING_WIND_MAX;
      break;
  }

  return min_speed + (rand() % (max_speed - min_speed + 1));
}

// Print the weather forecast
void print_weather_forecast(int weather, int temp, int wind_speed) {
  char *weather_string;

  switch (weather) {
    case SUNNY:
      weather_string = "Sunny";
      break;
    case CLOUDY:
      weather_string = "Cloudy";
      break;
    case RAINING:
      weather_string = "Raining";
      break;
    case SNOWING:
      weather_string = "Snowing";
      break;
  }

  printf("The weather forecast for today is %s, with a temperature of %d degrees Celsius and a wind speed of %d kilometers per hour.\n", weather_string, temp, wind_speed);
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Get the initial weather condition
  int weather = get_random_weather();

  // Get the initial temperature
  int temp = get_random_temperature(weather);

  // Get the initial wind speed
  int wind_speed = get_random_wind_speed(weather);

  // Print the initial weather forecast
  print_weather_forecast(weather, temp, wind_speed);

  // Simulate the weather for the next 24 hours
  for (int i = 0; i < 24; i++) {
    // Get the new weather condition
    weather = get_random_weather();

    // Get the new temperature
    temp = get_random_temperature(weather);

    // Get the new wind speed
    wind_speed = get_random_wind_speed(weather);

    // Print the updated weather forecast
    print_weather_forecast(weather, temp, wind_speed);
  }

  return 0;
}