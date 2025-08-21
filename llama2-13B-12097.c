//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMP 30
#define MIN_TEMP -10

// Define the weather conditions
typedef enum {
  SUNNY,
  CLOUDY,
  RAINY,
  THUNDERSTORM
} weather_t;

// Define the current weather
weather_t current_weather = SUNNY;

// Define the temperature range
int temperature_range = 10;

// Generate a random temperature
int random_temperature() {
  return (rand() % (MAX_TEMP - MIN_TEMP)) + MIN_TEMP;
}

// Generate a random weather condition
weather_t random_weather() {
  switch (rand() % 4) {
    case 0:
      return SUNNY;
    case 1:
      return CLOUDY;
    case 2:
      return RAINY;
    case 3:
      return THUNDERSTORM;
    default:
      return SUNNY;
  }
}

// Print the current weather and temperature
void print_weather() {
  printf("Current Weather: %s\n", current_weather == SUNNY ? "Sunny" : "Cloudy");
  printf("Temperature: %d\n", random_temperature());
}

// Update the current weather and temperature every second
void update_weather() {
  srand(time(NULL));
  current_weather = random_weather();
  temperature_range = random_temperature();
  print_weather();
}

int main() {
  update_weather();
  while (1) {
    update_weather();
  }
  return 0;
}