//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
enum weather { SUNNY, CLOUDY, RAINY, STORMY, SNOWY };

// Define the temperature range
#define MIN_TEMP 0
#define MAX_TEMP 40

// Define the precipitation range
#define MIN_PRECIP 0
#define MAX_PRECIP 100

// Generate a random weather condition
enum weather get_weather() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random number between 0 and 4
  int random_number = rand() % 5;

  // Return the corresponding weather condition
  switch (random_number) {
  case 0:
    return SUNNY;
  case 1:
    return CLOUDY;
  case 2:
    return RAINY;
  case 3:
    return STORMY;
  case 4:
    return SNOWY;
  default:
    return SUNNY;
  }
}

// Generate a random temperature
int get_temperature() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random number between MIN_TEMP and MAX_TEMP
  int random_number = (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;

  // Return the temperature
  return random_number;
}

// Generate a random precipitation
int get_precipitation() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random number between MIN_PRECIP and MAX_PRECIP
  int random_number = (rand() % (MAX_PRECIP - MIN_PRECIP + 1)) + MIN_PRECIP;

  // Return the precipitation
  return random_number;
}

// Print the weather forecast
void print_weather_forecast() {
  // Get the weather condition
  enum weather weather = get_weather();

  // Get the temperature
  int temperature = get_temperature();

  // Get the precipitation
  int precipitation = get_precipitation();

  // Print the weather forecast
  switch (weather) {
  case SUNNY:
    printf("The weather is sunny today with a temperature of %d degrees Celsius and no precipitation.\n", temperature);
    break;
  case CLOUDY:
    printf("The weather is cloudy today with a temperature of %d degrees Celsius and no precipitation.\n", temperature);
    break;
  case RAINY:
    printf("The weather is rainy today with a temperature of %d degrees Celsius and a precipitation of %d%%.\n", temperature, precipitation);
    break;
  case STORMY:
    printf("The weather is stormy today with a temperature of %d degrees Celsius and a precipitation of %d%%.\n", temperature, precipitation);
    break;
  case SNOWY:
    printf("The weather is snowy today with a temperature of %d degrees Celsius and a precipitation of %d%%.\n", temperature, precipitation);
    break;
  }
}

int main() {
  // Print the weather forecast for the next 7 days
  for (int i = 0; i < 7; i++) {
    print_weather_forecast();
    printf("\n");
  }

  return 0;
}