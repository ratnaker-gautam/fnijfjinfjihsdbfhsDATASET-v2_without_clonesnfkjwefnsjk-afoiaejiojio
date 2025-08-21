//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: relaxed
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
#define MAX_TEMP 100

// Define the humidity range
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

// Define the wind speed range
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 100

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

// Print the weather forecast
void print_weather_forecast() {
  int weather_condition = get_weather_condition();
  int temperature = get_temperature();
  int humidity = get_humidity();
  int wind_speed = get_wind_speed();

  printf("The weather forecast for today is:\n");
  printf("Weather condition: ");
  switch (weather_condition) {
    case SUNNY:
      printf("Sunny");
      break;
    case CLOUDY:
      printf("Cloudy");
      break;
    case RAINY:
      printf("Rainy");
      break;
    case STORMY:
      printf("Stormy");
      break;
  }
  printf("\n");
  printf("Temperature: %d degrees Fahrenheit\n", temperature);
  printf("Humidity: %d percent\n", humidity);
  printf("Wind speed: %d miles per hour\n", wind_speed);
}

int main() {
  srand(time(NULL));
  print_weather_forecast();
  return 0;
}