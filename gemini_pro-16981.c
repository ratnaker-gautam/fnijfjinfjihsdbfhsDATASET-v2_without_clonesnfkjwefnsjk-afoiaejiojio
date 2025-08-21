//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINING 2
#define SNOWING 3

// Define the transition probabilities
#define P_SUNNY_TO_CLOUDY 0.2
#define P_SUNNY_TO_RAINING 0.1
#define P_SUNNY_TO_SNOWING 0.05
#define P_CLOUDY_TO_SUNNY 0.3
#define P_CLOUDY_TO_RAINING 0.4
#define P_CLOUDY_TO_SNOWING 0.1
#define P_RAINING_TO_SUNNY 0.2
#define P_RAINING_TO_CLOUDY 0.5
#define P_RAINING_TO_SNOWING 0.1
#define P_SNOWING_TO_SUNNY 0.1
#define P_SNOWING_TO_CLOUDY 0.2
#define P_SNOWING_TO_RAINING 0.3

// Define the temperature ranges
#define MIN_TEMP_SUNNY 10
#define MAX_TEMP_SUNNY 25
#define MIN_TEMP_CLOUDY 5
#define MAX_TEMP_CLOUDY 15
#define MIN_TEMP_RAINING 0
#define MAX_TEMP_RAINING 10
#define MIN_TEMP_SNOWING -5
#define MAX_TEMP_SNOWING 5

// Generate a random number between 0 and 1
double random_double() {
  return (double)rand() / (double)RAND_MAX;
}

// Get the next weather condition
int next_weather_condition(int current_weather_condition) {
  double r = random_double();

  switch (current_weather_condition) {
    case SUNNY:
      if (r < P_SUNNY_TO_CLOUDY) {
        return CLOUDY;
      } else if (r < P_SUNNY_TO_RAINING) {
        return RAINING;
      } else if (r < P_SUNNY_TO_SNOWING) {
        return SNOWING;
      } else {
        return SUNNY;
      }
    case CLOUDY:
      if (r < P_CLOUDY_TO_SUNNY) {
        return SUNNY;
      } else if (r < P_CLOUDY_TO_RAINING) {
        return RAINING;
      } else if (r < P_CLOUDY_TO_SNOWING) {
        return SNOWING;
      } else {
        return CLOUDY;
      }
    case RAINING:
      if (r < P_RAINING_TO_SUNNY) {
        return SUNNY;
      } else if (r < P_RAINING_TO_CLOUDY) {
        return CLOUDY;
      } else if (r < P_RAINING_TO_SNOWING) {
        return SNOWING;
      } else {
        return RAINING;
      }
    case SNOWING:
      if (r < P_SNOWING_TO_SUNNY) {
        return SUNNY;
      } else if (r < P_SNOWING_TO_CLOUDY) {
        return CLOUDY;
      } else if (r < P_SNOWING_TO_RAINING) {
        return RAINING;
      } else {
        return SNOWING;
      }
  }

  return -1;
}

// Get the temperature for the given weather condition
int get_temperature(int weather_condition) {
  switch (weather_condition) {
    case SUNNY:
      return MIN_TEMP_SUNNY + (rand() % (MAX_TEMP_SUNNY - MIN_TEMP_SUNNY + 1));
    case CLOUDY:
      return MIN_TEMP_CLOUDY + (rand() % (MAX_TEMP_CLOUDY - MIN_TEMP_CLOUDY + 1));
    case RAINING:
      return MIN_TEMP_RAINING + (rand() % (MAX_TEMP_RAINING - MIN_TEMP_RAINING + 1));
    case SNOWING:
      return MIN_TEMP_SNOWING + (rand() % (MAX_TEMP_SNOWING - MIN_TEMP_SNOWING + 1));
  }

  return 0;
}

// Print the weather forecast
void print_weather_forecast(int weather_condition, int temperature) {
  switch (weather_condition) {
    case SUNNY:
      printf("The weather is sunny.\n");
      break;
    case CLOUDY:
      printf("The weather is cloudy.\n");
      break;
    case RAINING:
      printf("The weather is raining.\n");
      break;
    case SNOWING:
      printf("The weather is snowing.\n");
      break;
  }

  printf("The temperature is %d degrees Celsius.\n\n", temperature);
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Get the initial weather condition
  int weather_condition = SUNNY;

  // Print the initial weather forecast
  int temperature = get_temperature(weather_condition);
  print_weather_forecast(weather_condition, temperature);

  // Simulate the weather for the next 7 days
  for (int i = 0; i < 7; i++) {
    // Get the next weather condition
    weather_condition = next_weather_condition(weather_condition);

    // Get the temperature for the new weather condition
    temperature = get_temperature(weather_condition);

    // Print the weather forecast for the new day
    print_weather_forecast(weather_condition, temperature);
  }

  return 0;
}