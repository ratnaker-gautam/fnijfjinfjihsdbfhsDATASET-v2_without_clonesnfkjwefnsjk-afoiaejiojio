//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define STORMY 3

// Define the temperature range
#define MIN_TEMP 0
#define MAX_TEMP 100

// Define the humidity range
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

// Define the wind speed range
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 100

// Define the probability of each weather condition
#define SUNNY_PROB 0.5
#define CLOUDY_PROB 0.3
#define RAINY_PROB 0.1
#define STORMY_PROB 0.1

// Function to generate a random number between two values
int random_range(int min, int max) {
  return min + rand() % (max - min + 1);
}

// Function to generate a random weather condition
int generate_weather_condition() {
  double random = (double)rand() / RAND_MAX;

  if (random < SUNNY_PROB) {
    return SUNNY;
  } else if (random < SUNNY_PROB + CLOUDY_PROB) {
    return CLOUDY;
  } else if (random < SUNNY_PROB + CLOUDY_PROB + RAINY_PROB) {
    return RAINY;
  } else {
    return STORMY;
  }
}

// Function to generate a random temperature
int generate_temperature() {
  return random_range(MIN_TEMP, MAX_TEMP);
}

// Function to generate a random humidity
int generate_humidity() {
  return random_range(MIN_HUMIDITY, MAX_HUMIDITY);
}

// Function to generate a random wind speed
int generate_wind_speed() {
  return random_range(MIN_WIND_SPEED, MAX_WIND_SPEED);
}

// Function to print the weather conditions
void print_weather_conditions(int weather_condition, int temperature, int humidity, int wind_speed) {
  char *weather_condition_string;

  switch (weather_condition) {
    case SUNNY:
      weather_condition_string = "Sunny";
      break;
    case CLOUDY:
      weather_condition_string = "Cloudy";
      break;
    case RAINY:
      weather_condition_string = "Rainy";
      break;
    case STORMY:
      weather_condition_string = "Stormy";
      break;
  }

  printf("Weather conditions: %s\n", weather_condition_string);
  printf("Temperature: %d degrees Celsius\n", temperature);
  printf("Humidity: %d%%\n", humidity);
  printf("Wind speed: %d km/h\n", wind_speed);
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Generate the weather conditions
  int weather_condition = generate_weather_condition();

  // Generate the temperature
  int temperature = generate_temperature();

  // Generate the humidity
  int humidity = generate_humidity();

  // Generate the wind speed
  int wind_speed = generate_wind_speed();

  // Print the weather conditions
  print_weather_conditions(weather_condition, temperature, humidity, wind_speed);

  return 0;
}