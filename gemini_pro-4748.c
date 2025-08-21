//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINING 2
#define SNOWING 3

// Define the probability of each weather condition
#define SUNNY_PROB 0.4
#define CLOUDY_PROB 0.3
#define RAINING_PROB 0.2
#define SNOWING_PROB 0.1

// Define the temperature range for each weather condition
#define SUNNY_TEMP_MIN 10
#define SUNNY_TEMP_MAX 25
#define CLOUDY_TEMP_MIN 5
#define CLOUDY_TEMP_MAX 15
#define RAINING_TEMP_MIN 0
#define RAINING_TEMP_MAX 10
#define SNOWING_TEMP_MIN -5
#define SNOWING_TEMP_MAX 5

// Define the wind speed range for each weather condition
#define SUNNY_WIND_MIN 0
#define SUNNY_WIND_MAX 10
#define CLOUDY_WIND_MIN 5
#define CLOUDY_WIND_MAX 15
#define RAINING_WIND_MIN 10
#define RAINING_WIND_MAX 20
#define SNOWING_WIND_MIN 15
#define SNOWING_WIND_MAX 25

// Generate a random weather condition
int get_weather_condition() {
  double r = (double)rand() / RAND_MAX;

  if (r < SUNNY_PROB) {
    return SUNNY;
  } else if (r < SUNNY_PROB + CLOUDY_PROB) {
    return CLOUDY;
  } else if (r < SUNNY_PROB + CLOUDY_PROB + RAINING_PROB) {
    return RAINING;
  } else {
    return SNOWING;
  }
}

// Generate a random temperature based on the weather condition
int get_temperature(int weather_condition) {
  int min_temp, max_temp;

  switch (weather_condition) {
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

// Generate a random wind speed based on the weather condition
int get_wind_speed(int weather_condition) {
  int min_wind, max_wind;

  switch (weather_condition) {
    case SUNNY:
      min_wind = SUNNY_WIND_MIN;
      max_wind = SUNNY_WIND_MAX;
      break;
    case CLOUDY:
      min_wind = CLOUDY_WIND_MIN;
      max_wind = CLOUDY_WIND_MAX;
      break;
    case RAINING:
      min_wind = RAINING_WIND_MIN;
      max_wind = RAINING_WIND_MAX;
      break;
    case SNOWING:
      min_wind = SNOWING_WIND_MIN;
      max_wind = SNOWING_WIND_MAX;
      break;
  }

  return min_wind + (rand() % (max_wind - min_wind + 1));
}

// Print the weather forecast
void print_weather_forecast(int weather_condition, int temperature, int wind_speed) {
  char *weather_condition_str;

  switch (weather_condition) {
    case SUNNY:
      weather_condition_str = "Sunny";
      break;
    case CLOUDY:
      weather_condition_str = "Cloudy";
      break;
    case RAINING:
      weather_condition_str = "Raining";
      break;
    case SNOWING:
      weather_condition_str = "Snowing";
      break;
  }

  printf("The weather forecast for today is %s, with a temperature of %d degrees Celsius and a wind speed of %d kilometers per hour.\n", weather_condition_str, temperature, wind_speed);
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Generate a random weather condition
  int weather_condition = get_weather_condition();

  // Generate a random temperature based on the weather condition
  int temperature = get_temperature(weather_condition);

  // Generate a random wind speed based on the weather condition
  int wind_speed = get_wind_speed(weather_condition);

  // Print the weather forecast
  print_weather_forecast(weather_condition, temperature, wind_speed);

  return 0;
}