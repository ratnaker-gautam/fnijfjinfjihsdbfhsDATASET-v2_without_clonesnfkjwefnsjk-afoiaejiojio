//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Weather types
#define SUNNY 1
#define CLOUDY 2
#define RAINING 3
#define SNOWING 4

// Temperature ranges
#define COLD_MIN -20
#define COLD_MAX 10
#define MILD_MIN 11
#define MILD_MAX 25
#define WARM_MIN 26
#define WARM_MAX 35

// Humidity ranges
#define LOW_HUMIDITY 0.2
#define HIGH_HUMIDITY 0.8

// Wind speed ranges
#define LOW_WIND_SPEED 0.0
#define HIGH_WIND_SPEED 10.0

// Precipitation ranges
#define NO_PRECIPITATION 0.0
#define LIGHT_PRECIPITATION 0.1
#define HEAVY_PRECIPITATION 0.5

// Function to generate a random weather type
int generate_weather_type() {
  // Initialize random number generator
  srand(time(NULL));

  // Generate a random number between 1 and 4
  int weather_type = rand() % 4 + 1;

  return weather_type;
}

// Function to generate a random temperature
int generate_temperature(int weather_type) {
  // Generate a random number between the minimum and maximum temperature ranges for the given weather type
  int temperature;
  switch (weather_type) {
    case SUNNY:
      temperature = rand() % (WARM_MAX - WARM_MIN + 1) + WARM_MIN;
      break;
    case CLOUDY:
      temperature = rand() % (MILD_MAX - MILD_MIN + 1) + MILD_MIN;
      break;
    case RAINING:
      temperature = rand() % (COLD_MAX - COLD_MIN + 1) + COLD_MIN;
      break;
    case SNOWING:
      temperature = rand() % (COLD_MAX - COLD_MIN + 1) + COLD_MIN;
      break;
  }

  return temperature;
}

// Function to generate a random humidity
double generate_humidity() {
  // Generate a random number between the low and high humidity ranges
  double humidity = rand() % ((int)(HIGH_HUMIDITY * 100) - (int)(LOW_HUMIDITY * 100)) / 100.0 + LOW_HUMIDITY;

  return humidity;
}

// Function to generate a random wind speed
double generate_wind_speed() {
  // Generate a random number between the low and high wind speed ranges
  double wind_speed = rand() % ((int)(HIGH_WIND_SPEED * 100) - (int)(LOW_WIND_SPEED * 100)) / 100.0 + LOW_WIND_SPEED;

  return wind_speed;
}

// Function to generate a random precipitation
double generate_precipitation() {
  // Generate a random number between the no precipitation and heavy precipitation ranges
  double precipitation = rand() % ((int)(HEAVY_PRECIPITATION * 100) - (int)(NO_PRECIPITATION * 100)) / 100.0 + NO_PRECIPITATION;

  return precipitation;
}

// Main function
int main() {
  // Generate a random weather type
  int weather_type = generate_weather_type();

  // Generate a random temperature
  int temperature = generate_temperature(weather_type);

  // Generate a random humidity
  double humidity = generate_humidity();

  // Generate a random wind speed
  double wind_speed = generate_wind_speed();

  // Generate a random precipitation
  double precipitation = generate_precipitation();

  // Print the weather simulation
  printf("Weather Simulation:\n");
  printf("Weather type: ");
  switch (weather_type) {
    case SUNNY:
      printf("Sunny");
      break;
    case CLOUDY:
      printf("Cloudy");
      break;
    case RAINING:
      printf("Raining");
      break;
    case SNOWING:
      printf("Snowing");
      break;
  }
  printf("\n");
  printf("Temperature: %d degrees Celsius\n", temperature);
  printf("Humidity: %.2f%%\n", humidity * 100);
  printf("Wind speed: %.2f m/s\n", wind_speed);
  printf("Precipitation: %.2f mm\n", precipitation);

  return 0;
}