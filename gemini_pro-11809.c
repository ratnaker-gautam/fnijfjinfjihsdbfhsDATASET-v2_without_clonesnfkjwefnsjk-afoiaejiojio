//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define STORMY 3

// Define the temperature range
#define MIN_TEMP 0
#define MAX_TEMP 30

// Define the humidity range
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

// Define the wind speed range
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 100

// Define the precipitation range
#define MIN_PRECIPITATION 0
#define MAX_PRECIPITATION 100

// Generate a random weather condition
int get_weather_condition() {
  return rand() % 4;
}

// Generate a random temperature
int get_temperature() {
  return rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
}

// Generate a random humidity
int get_humidity() {
  return rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;
}

// Generate a random wind speed
int get_wind_speed() {
  return rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1) + MIN_WIND_SPEED;
}

// Generate a random precipitation
int get_precipitation() {
  return rand() % (MAX_PRECIPITATION - MIN_PRECIPITATION + 1) + MIN_PRECIPITATION;
}

// Print the weather forecast
void print_weather_forecast(int weather_condition, int temperature, int humidity, int wind_speed, int precipitation) {
  switch (weather_condition) {
    case SUNNY:
      printf("Today's weather will be sunny with a temperature of %d degrees Celsius, humidity of %d percent, wind speed of %d kilometers per hour, and no precipitation.\n", temperature, humidity, wind_speed);
      break;
    case CLOUDY:
      printf("Today's weather will be cloudy with a temperature of %d degrees Celsius, humidity of %d percent, wind speed of %d kilometers per hour, and no precipitation.\n", temperature, humidity, wind_speed);
      break;
    case RAINY:
      printf("Today's weather will be rainy with a temperature of %d degrees Celsius, humidity of %d percent, wind speed of %d kilometers per hour, and precipitation of %d millimeters.\n", temperature, humidity, wind_speed, precipitation);
      break;
    case STORMY:
      printf("Today's weather will be stormy with a temperature of %d degrees Celsius, humidity of %d percent, wind speed of %d kilometers per hour, and precipitation of %d millimeters.\n", temperature, humidity, wind_speed, precipitation);
      break;
  }
}

// Main function
int main() {
  // Initialize the random seed
  srand(time(NULL));

  // Generate the weather forecast
  int weather_condition = get_weather_condition();
  int temperature = get_temperature();
  int humidity = get_humidity();
  int wind_speed = get_wind_speed();
  int precipitation = get_precipitation();

  // Print the weather forecast
  print_weather_forecast(weather_condition, temperature, humidity, wind_speed, precipitation);

  return 0;
}