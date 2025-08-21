//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define SNOWY 3

// Define the temperature range
#define MIN_TEMP -20
#define MAX_TEMP 40

// Define the wind speed range
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 100

// Define the humidity range
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

// Define the precipitation range
#define MIN_PRECIPITATION 0
#define MAX_PRECIPITATION 100

// Generate a random number between min and max
#define RAND_RANGE(min, max) ((rand() % (max - min + 1)) + min)

// Initialize the weather simulation
int main() {
  // Set the random seed
  srand(time(NULL));

  // Generate the weather conditions
  int weather = RAND_RANGE(SUNNY, SNOWY);

  // Generate the temperature
  int temperature = RAND_RANGE(MIN_TEMP, MAX_TEMP);

  // Generate the wind speed
  int wind_speed = RAND_RANGE(MIN_WIND_SPEED, MAX_WIND_SPEED);

  // Generate the humidity
  int humidity = RAND_RANGE(MIN_HUMIDITY, MAX_HUMIDITY);

  // Generate the precipitation
  int precipitation = RAND_RANGE(MIN_PRECIPITATION, MAX_PRECIPITATION);

  // Print the weather conditions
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

  // Print the temperature
  printf("The temperature is %d degrees Celsius.\n", temperature);

  // Print the wind speed
  printf("The wind speed is %d kilometers per hour.\n", wind_speed);

  // Print the humidity
  printf("The humidity is %d percent.\n", humidity);

  // Print the precipitation
  printf("The precipitation is %d millimeters.\n", precipitation);

  return 0;
}