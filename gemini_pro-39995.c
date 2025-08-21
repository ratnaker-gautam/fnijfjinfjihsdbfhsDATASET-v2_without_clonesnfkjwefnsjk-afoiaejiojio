//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define SNOWY 3

// Define the temperature range
#define MIN_TEMP 0
#define MAX_TEMP 40

// Define the wind speed range
#define MIN_WIND 0
#define MAX_WIND 20

// Generate a random weather condition
int get_weather() {
  return rand() % 4;
}

// Generate a random temperature
int get_temperature() {
  return rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
}

// Generate a random wind speed
int get_wind_speed() {
  return rand() % (MAX_WIND - MIN_WIND + 1) + MIN_WIND;
}

// Print the weather conditions
void print_weather(int weather, int temperature, int wind_speed) {
  switch (weather) {
    case SUNNY:
      printf("The weather is sunny.\n");
      break;
    case CLOUDY:
      printf("The weather is cloudy.\n");
      break;
    case RAINY:
      printf("The weather is rainy.\n");
      break;
    case SNOWY:
      printf("The weather is snowy.\n");
      break;
  }

  printf("The temperature is %d degrees Celsius.\n", temperature);
  printf("The wind speed is %d kilometers per hour.\n", wind_speed);
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Generate the weather conditions
  int weather = get_weather();
  int temperature = get_temperature();
  int wind_speed = get_wind_speed();

  // Print the weather conditions
  print_weather(weather, temperature, wind_speed);

  return 0;
}