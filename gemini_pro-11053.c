//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather types
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define SNOWY 3

// Define the temperature range
#define MIN_TEMP 0
#define MAX_TEMP 100

// Define the humidity range
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

// Define the wind speed range
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 100

// Define the probability of each weather type
#define SUNNY_PROB 0.5
#define CLOUDY_PROB 0.3
#define RAINY_PROB 0.1
#define SNOWY_PROB 0.1

// Generate a random number between min and max
int rand_range(int min, int max) {
  return (rand() % (max - min + 1)) + min;
}

// Generate a random weather type
int rand_weather() {
  double r = rand() / (RAND_MAX + 1.0);
  if (r < SUNNY_PROB) {
    return SUNNY;
  } else if (r < SUNNY_PROB + CLOUDY_PROB) {
    return CLOUDY;
  } else if (r < SUNNY_PROB + CLOUDY_PROB + RAINY_PROB) {
    return RAINY;
  } else {
    return SNOWY;
  }
}

// Generate a random temperature
int rand_temp() {
  return rand_range(MIN_TEMP, MAX_TEMP);
}

// Generate a random humidity
int rand_humidity() {
  return rand_range(MIN_HUMIDITY, MAX_HUMIDITY);
}

// Generate a random wind speed
int rand_wind_speed() {
  return rand_range(MIN_WIND_SPEED, MAX_WIND_SPEED);
}

// Print the weather report
void print_weather(int weather, int temp, int humidity, int wind_speed) {
  char *weather_str;
  switch (weather) {
    case SUNNY:
      weather_str = "Sunny";
      break;
    case CLOUDY:
      weather_str = "Cloudy";
      break;
    case RAINY:
      weather_str = "Rainy";
      break;
    case SNOWY:
      weather_str = "Snowy";
      break;
  }
  printf("The weather is %s, with a temperature of %d degrees, a humidity of %d%%, and a wind speed of %d mph.\n", weather_str, temp, humidity, wind_speed);
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Generate a random weather report
  int weather = rand_weather();
  int temp = rand_temp();
  int humidity = rand_humidity();
  int wind_speed = rand_wind_speed();

  // Print the weather report
  print_weather(weather, temp, humidity, wind_speed);

  return 0;
}