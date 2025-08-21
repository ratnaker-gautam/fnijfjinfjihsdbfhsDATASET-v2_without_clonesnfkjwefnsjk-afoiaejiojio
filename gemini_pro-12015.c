//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: ephemeral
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

// Define the precipitation range
#define MIN_PRECIP 0
#define MAX_PRECIP 10

// Define the wind speed range
#define MIN_WIND 0
#define MAX_WIND 10

// Generate a random weather condition
int get_weather() {
  return rand() % 4;
}

// Generate a random temperature
int get_temperature() {
  return (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;
}

// Generate a random precipitation level
int get_precipitation() {
  return (rand() % (MAX_PRECIP - MIN_PRECIP + 1)) + MIN_PRECIP;
}

// Generate a random wind speed
int get_wind_speed() {
  return (rand() % (MAX_WIND - MIN_WIND + 1)) + MIN_WIND;
}

// Print the weather report
void print_weather_report(int weather, int temp, int precip, int wind) {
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

  printf("The temperature is %d degrees Celsius.\n", temp);
  printf("The precipitation level is %d mm.\n", precip);
  printf("The wind speed is %d km/h.\n", wind);
}

// Main function
int main() {
  // Set the random seed
  srand(time(NULL));

  // Get the weather conditions
  int weather = get_weather();
  int temp = get_temperature();
  int precip = get_precipitation();
  int wind = get_wind_speed();

  // Print the weather report
  print_weather_report(weather, temp, precip, wind);

  return 0;
}