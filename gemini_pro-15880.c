//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: standalone
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

// Define the possible weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINING 2
#define SNOWING 3

// Define the probability of each weather condition
#define SUNNY_PROB 0.5
#define CLOUDY_PROB 0.25
#define RAINING_PROB 0.15
#define SNOWING_PROB 0.1

// Define the temperature range for each weather condition
#define SUNNY_TEMP_MIN 10
#define SUNNY_TEMP_MAX 25
#define CLOUDY_TEMP_MIN 5
#define CLOUDY_TEMP_MAX 15
#define RAINING_TEMP_MIN 0
#define RAINING_TEMP_MAX 10
#define SNOWING_TEMP_MIN -5
#define SNOWING_TEMP_MAX 5

// Define the humidity range for each weather condition
#define SUNNY_HUMIDITY_MIN 20
#define SUNNY_HUMIDITY_MAX 60
#define CLOUDY_HUMIDITY_MIN 40
#define CLOUDY_HUMIDITY_MAX 80
#define RAINING_HUMIDITY_MIN 60
#define RAINING_HUMIDITY_MAX 100
#define SNOWING_HUMIDITY_MIN 80
#define SNOWING_HUMIDITY_MAX 100

// Generate a random number between 0 and 1
double rand01() {
  return (double)rand() / RAND_MAX;
}

// Generate a random weather condition
int generate_weather() {
  double r = rand01();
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

// Generate a random temperature for a given weather condition
int generate_temperature(int weather) {
  switch (weather) {
    case SUNNY:
      return SUNNY_TEMP_MIN + rand() % (SUNNY_TEMP_MAX - SUNNY_TEMP_MIN + 1);
    case CLOUDY:
      return CLOUDY_TEMP_MIN + rand() % (CLOUDY_TEMP_MAX - CLOUDY_TEMP_MIN + 1);
    case RAINING:
      return RAINING_TEMP_MIN + rand() % (RAINING_TEMP_MAX - RAINING_TEMP_MIN + 1);
    case SNOWING:
      return SNOWING_TEMP_MIN + rand() % (SNOWING_TEMP_MAX - SNOWING_TEMP_MIN + 1);
  }
}

// Generate a random humidity for a given weather condition
int generate_humidity(int weather) {
  switch (weather) {
    case SUNNY:
      return SUNNY_HUMIDITY_MIN + rand() % (SUNNY_HUMIDITY_MAX - SUNNY_HUMIDITY_MIN + 1);
    case CLOUDY:
      return CLOUDY_HUMIDITY_MIN + rand() % (CLOUDY_HUMIDITY_MAX - CLOUDY_HUMIDITY_MIN + 1);
    case RAINING:
      return RAINING_HUMIDITY_MIN + rand() % (RAINING_HUMIDITY_MAX - RAINING_HUMIDITY_MIN + 1);
    case SNOWING:
      return SNOWING_HUMIDITY_MIN + rand() % (SNOWING_HUMIDITY_MAX - SNOWING_HUMIDITY_MIN + 1);
  }
}

// Print the weather conditions
void print_weather(int weather, int temperature, int humidity) {
  switch (weather) {
    case SUNNY:
      printf("Sunny\n");
      break;
    case CLOUDY:
      printf("Cloudy\n");
      break;
    case RAINING:
      printf("Raining\n");
      break;
    case SNOWING:
      printf("Snowing\n");
      break;
  }
  printf("Temperature: %d degrees Celsius\n", temperature);
  printf("Humidity: %d%%\n", humidity);
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate the weather conditions
  int weather = generate_weather();
  int temperature = generate_temperature(weather);
  int humidity = generate_humidity(weather);

  // Print the weather conditions
  print_weather(weather, temperature, humidity);

  return 0;
}