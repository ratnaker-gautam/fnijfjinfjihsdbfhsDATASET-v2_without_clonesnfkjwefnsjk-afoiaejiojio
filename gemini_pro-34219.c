//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: complete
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

// Generate a random weather condition
int get_weather_condition() {
  return rand() % 4;
}

// Generate a random temperature
int get_temperature() {
  return MIN_TEMP + (rand() % (MAX_TEMP - MIN_TEMP + 1));
}

// Generate a random humidity level
int get_humidity() {
  return MIN_HUMIDITY + (rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1));
}

// Generate a random wind speed
int get_wind_speed() {
  return MIN_WIND_SPEED + (rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1));
}

// Print the weather forecast
void print_weather_forecast(int weather_condition, int temperature, int humidity, int wind_speed) {
  switch (weather_condition) {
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
  printf(" with a temperature of %d degrees, a humidity of %d%%, and a wind speed of %d mph.\n", temperature, humidity, wind_speed);
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random weather forecast
  int weather_condition = get_weather_condition();
  int temperature = get_temperature();
  int humidity = get_humidity();
  int wind_speed = get_wind_speed();

  // Print the weather forecast
  print_weather_forecast(weather_condition, temperature, humidity, wind_speed);

  return 0;
}