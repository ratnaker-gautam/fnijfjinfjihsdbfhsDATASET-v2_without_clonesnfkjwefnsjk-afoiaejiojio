//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: retro
#include <stdio.h>
#include <time.h>
#include <stdlib.h>

// Define the weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define STORMY 3
#define SNOWY 4

// Define the temperature range
#define MIN_TEMP 0
#define MAX_TEMP 100

// Define the humidity range
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

// Define the wind speed range
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 100

// Define the cloud cover range
#define MIN_CLOUD_COVER 0
#define MAX_CLOUD_COVER 100

// Get a random number between two values
int get_random_number(int min, int max) {
  return (rand() % (max - min + 1)) + min;
}

// Generate a random weather condition
int get_random_weather_condition() {
  return get_random_number(SUNNY, STORMY);
}

// Generate a random temperature
int get_random_temperature() {
  return get_random_number(MIN_TEMP, MAX_TEMP);
}

// Generate a random humidity
int get_random_humidity() {
  return get_random_number(MIN_HUMIDITY, MAX_HUMIDITY);
}

// Generate a random wind speed
int get_random_wind_speed() {
  return get_random_number(MIN_WIND_SPEED, MAX_WIND_SPEED);
}

// Generate a random cloud cover
int get_random_cloud_cover() {
  return get_random_number(MIN_CLOUD_COVER, MAX_CLOUD_COVER);
}

// Print the weather forecast
void print_weather_forecast(int weather_condition, int temperature, int humidity, int wind_speed, int cloud_cover) {
  // Print the weather condition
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
    case SNOWY:
      printf("Snowy");
      break;
  }

  // Print the temperature
  printf(" | Temperature: %d°F", temperature);

  // Print the humidity
  printf(" | Humidity: %d%%", humidity);

  // Print the wind speed
  printf(" | Wind speed: %d mph", wind_speed);

  // Print the cloud cover
  printf(" | Cloud cover: %d%%", cloud_cover);

  // Print a newline
  printf("\n");
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random weather forecast
  int weather_condition = get_random_weather_condition();
  int temperature = get_random_temperature();
  int humidity = get_random_humidity();
  int wind_speed = get_random_wind_speed();
  int cloud_cover = get_random_cloud_cover();

  // Print the weather forecast
  print_weather_forecast(weather_condition, temperature, humidity, wind_speed, cloud_cover);

  return 0;
}