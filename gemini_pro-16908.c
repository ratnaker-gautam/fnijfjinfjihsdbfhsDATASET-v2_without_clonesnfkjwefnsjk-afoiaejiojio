//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: irregular
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

// Define the weather types
#define SUNNY 0
#define CLOUDY 1
#define RAINING 2
#define SNOWING 3

// Define the weather probabilities
#define SUNNY_PROB 0.4
#define CLOUDY_PROB 0.3
#define RAINING_PROB 0.2
#define SNOWING_PROB 0.1

// Define the temperature range
#define MIN_TEMP -10
#define MAX_TEMP 30

// Generate a random weather type
int get_weather_type() {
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

// Generate a random temperature
int get_temperature() {
  return MIN_TEMP + (int)((MAX_TEMP - MIN_TEMP) * (double)rand() / RAND_MAX);
}

// Print the weather forecast
void print_weather_forecast(int weather_type, int temperature) {
  switch (weather_type) {
    case SUNNY:
      printf("The weather is sunny today. ");
      break;
    case CLOUDY:
      printf("The weather is cloudy today. ");
      break;
    case RAINING:
      printf("The weather is raining today. ");
      break;
    case SNOWING:
      printf("The weather is snowing today. ");
      break;
  }
  printf("The temperature is %d degrees Celsius.\n", temperature);
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random weather type and temperature
  int weather_type = get_weather_type();
  int temperature = get_temperature();

  // Print the weather forecast
  print_weather_forecast(weather_type, temperature);

  return 0;
}