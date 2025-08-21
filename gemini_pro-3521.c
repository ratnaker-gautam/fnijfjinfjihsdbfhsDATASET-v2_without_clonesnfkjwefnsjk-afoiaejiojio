//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: creative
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

// Define the seed for the random number generator
#define SEED 42

// Generate a random weather condition
int get_weather_condition() {
  int r = rand() % 100;
  if (r < SUNNY_PROB * 100) {
    return SUNNY;
  } else if (r < (SUNNY_PROB + CLOUDY_PROB) * 100) {
    return CLOUDY;
  } else if (r < (SUNNY_PROB + CLOUDY_PROB + RAINY_PROB) * 100) {
    return RAINY;
  } else {
    return STORMY;
  }
}

// Generate a random temperature
int get_temperature() {
  return MIN_TEMP + rand() % (MAX_TEMP - MIN_TEMP + 1);
}

// Generate a random humidity
int get_humidity() {
  return MIN_HUMIDITY + rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1);
}

// Generate a random wind speed
int get_wind_speed() {
  return MIN_WIND_SPEED + rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1);
}

// Print the weather conditions
void print_weather(int weather_condition, int temperature, int humidity, int wind_speed) {
  switch (weather_condition) {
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

  printf("The temperature is %d degrees Fahrenheit.\n", temperature);
  printf("The humidity is %d%%.\n", humidity);
  printf("The wind speed is %d miles per hour.\n", wind_speed);
}

// Main function
int main() {
  // Seed the random number generator
  srand(SEED);

  // Generate the weather conditions
  int weather_condition = get_weather_condition();
  int temperature = get_temperature();
  int humidity = get_humidity();
  int wind_speed = get_wind_speed();

  // Print the weather conditions
  print_weather(weather_condition, temperature, humidity, wind_speed);

  return 0;
}