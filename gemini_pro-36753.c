//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
#define SUNNY 1
#define CLOUDY 2
#define RAINY 3
#define SNOWY 4

// Define the temperature range
#define MIN_TEMP -10
#define MAX_TEMP 40

// Define the wind speed range
#define MIN_WIND 0
#define MAX_WIND 100

// Define the humidity range
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

// Generate a random weather condition
int get_weather() {
  return rand() % 4 + 1;
}

// Generate a random temperature
int get_temperature() {
  return rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
}

// Generate a random wind speed
int get_wind_speed() {
  return rand() % (MAX_WIND - MIN_WIND + 1) + MIN_WIND;
}

// Generate a random humidity
int get_humidity() {
  return rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;
}

// Print the weather conditions
void print_weather(int weather, int temperature, int wind_speed, int humidity) {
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
  printf("The humidity is %d percent.\n", humidity);
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Get the weather conditions
  int weather = get_weather();
  int temperature = get_temperature();
  int wind_speed = get_wind_speed();
  int humidity = get_humidity();

  // Print the weather conditions
  print_weather(weather, temperature, wind_speed, humidity);

  return 0;
}