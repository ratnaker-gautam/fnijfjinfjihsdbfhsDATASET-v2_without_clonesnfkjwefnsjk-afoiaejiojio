//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: real-life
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
  int condition = rand() % 4;
  return condition;
}

// Generate a random temperature
int get_temperature() {
  int temperature = (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;
  return temperature;
}

// Generate a random humidity
int get_humidity() {
  int humidity = (rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1)) + MIN_HUMIDITY;
  return humidity;
}

// Generate a random wind speed
int get_wind_speed() {
  int wind_speed = (rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1)) + MIN_WIND_SPEED;
  return wind_speed;
}

// Print the weather forecast
void print_weather_forecast(int condition, int temperature, int humidity, int wind_speed) {
  char *weather_conditions[] = {"Sunny", "Cloudy", "Rainy", "Stormy"};
  printf("Today's weather forecast:\n");
  printf("Condition: %s\n", weather_conditions[condition]);
  printf("Temperature: %d degrees Celsius\n", temperature);
  printf("Humidity: %d%%\n", humidity);
  printf("Wind speed: %d km/h\n", wind_speed);
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Generate the weather forecast
  int condition = get_weather_condition();
  int temperature = get_temperature();
  int humidity = get_humidity();
  int wind_speed = get_wind_speed();

  // Print the weather forecast
  print_weather_forecast(condition, temperature, humidity, wind_speed);

  return 0;
}