//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
typedef enum {
  SUNNY,
  CLOUDY,
  RAINY,
  STORMY
} weather_condition;

// Define the temperature range
#define MIN_TEMP 0
#define MAX_TEMP 40

// Define the humidity range
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

// Generate a random weather condition
weather_condition generate_weather_condition() {
  int random_number = rand() % 4;
  switch (random_number) {
    case 0:
      return SUNNY;
    case 1:
      return CLOUDY;
    case 2:
      return RAINY;
    case 3:
      return STORMY;
    default:
      return SUNNY;
  }
}

// Generate a random temperature
int generate_temperature() {
  return rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
}

// Generate a random humidity
int generate_humidity() {
  return rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;
}

// Print the weather conditions
void print_weather_conditions(weather_condition condition, int temperature, int humidity) {
  printf("Weather conditions:\n");
  printf("  Condition: ");
  switch (condition) {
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
  printf("\n");
  printf("  Temperature: %d degrees Celsius\n", temperature);
  printf("  Humidity: %d%%\n", humidity);
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Generate the weather conditions
  weather_condition condition = generate_weather_condition();
  int temperature = generate_temperature();
  int humidity = generate_humidity();

  // Print the weather conditions
  print_weather_conditions(condition, temperature, humidity);

  return 0;
}