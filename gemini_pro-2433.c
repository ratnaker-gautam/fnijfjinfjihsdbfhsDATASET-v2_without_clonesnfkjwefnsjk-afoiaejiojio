//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Define the weather types
#define SUNNY 1
#define CLOUDY 2
#define RAINY 3
#define SNOWY 4

// Define the temperature range
#define MIN_TEMP -20
#define MAX_TEMP 40

// Define the wind speed range
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 100

// Define the precipitation range
#define MIN_PRECIPITATION 0
#define MAX_PRECIPITATION 100

// Generate a random weather type
int get_weather_type() {
  int weather_type = rand() % 4 + 1;
  return weather_type;
}

// Generate a random temperature
int get_temperature() {
  int temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
  return temperature;
}

// Generate a random wind speed
int get_wind_speed() {
  int wind_speed = rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1) + MIN_WIND_SPEED;
  return wind_speed;
}

// Generate a random precipitation amount
int get_precipitation() {
  int precipitation = rand() % (MAX_PRECIPITATION - MIN_PRECIPITATION + 1) + MIN_PRECIPITATION;
  return precipitation;
}

// Print the weather report
void print_weather_report(int weather_type, int temperature, int wind_speed, int precipitation) {
  switch (weather_type) {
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
  printf("The precipitation amount is %d millimeters.\n", precipitation);
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Generate a random weather report
  int weather_type = get_weather_type();
  int temperature = get_temperature();
  int wind_speed = get_wind_speed();
  int precipitation = get_precipitation();

  // Print the weather report
  print_weather_report(weather_type, temperature, wind_speed, precipitation);

  return 0;
}