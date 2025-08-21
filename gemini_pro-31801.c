//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
#define SUNNY 1
#define RAINY 2
#define SNOWY 3
#define WINDY 4

// Define the probability of each weather condition
#define SUNNY_PROB 0.5
#define RAINY_PROB 0.25
#define SNOWY_PROB 0.15
#define WINDY_PROB 0.1

// Define the temperature range for each weather condition
#define SUNNY_TEMP_MIN 10
#define SUNNY_TEMP_MAX 25
#define RAINY_TEMP_MIN 5
#define RAINY_TEMP_MAX 15
#define SNOWY_TEMP_MIN -5
#define SNOWY_TEMP_MAX 5
#define WINDY_TEMP_MIN 0
#define WINDY_TEMP_MAX 10

// Generate a random weather condition
int get_weather() {
  double r = (double)rand() / (double)RAND_MAX;
  if (r < SUNNY_PROB) {
    return SUNNY;
  } else if (r < SUNNY_PROB + RAINY_PROB) {
    return RAINY;
  } else if (r < SUNNY_PROB + RAINY_PROB + SNOWY_PROB) {
    return SNOWY;
  } else {
    return WINDY;
  }
}

// Generate a random temperature for a given weather condition
int get_temperature(int weather) {
  int min, max;
  switch (weather) {
    case SUNNY:
      min = SUNNY_TEMP_MIN;
      max = SUNNY_TEMP_MAX;
      break;
    case RAINY:
      min = RAINY_TEMP_MIN;
      max = RAINY_TEMP_MAX;
      break;
    case SNOWY:
      min = SNOWY_TEMP_MIN;
      max = SNOWY_TEMP_MAX;
      break;
    case WINDY:
      min = WINDY_TEMP_MIN;
      max = WINDY_TEMP_MAX;
      break;
  }
  return min + rand() % (max - min + 1);
}

// Print the weather forecast
void print_weather(int weather, int temperature) {
  switch (weather) {
    case SUNNY:
      printf("The weather is sunny and the temperature is %d degrees.\n",
             temperature);
      break;
    case RAINY:
      printf("The weather is rainy and the temperature is %d degrees.\n",
             temperature);
      break;
    case SNOWY:
      printf("The weather is snowy and the temperature is %d degrees.\n",
             temperature);
      break;
    case WINDY:
      printf("The weather is windy and the temperature is %d degrees.\n",
             temperature);
      break;
  }
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Get the weather forecast
  int weather = get_weather();
  int temperature = get_temperature(weather);

  // Print the weather forecast
  print_weather(weather, temperature);

  return 0;
}