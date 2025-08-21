//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: intelligent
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

// Define the precipitation range
#define MIN_PRECIPITATION 0
#define MAX_PRECIPITATION 100

// Define the time interval for the simulation
#define TIME_INTERVAL 1

// Create a struct to store the weather conditions
typedef struct {
  int condition;
  int temperature;
  int humidity;
  int wind_speed;
  int precipitation;
} Weather;

// Create a function to generate a random weather condition
int generate_weather_condition() {
  return rand() % 4;
}

// Create a function to generate a random temperature
int generate_temperature() {
  return rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
}

// Create a function to generate a random humidity
int generate_humidity() {
  return rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;
}

// Create a function to generate a random wind speed
int generate_wind_speed() {
  return rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1) + MIN_WIND_SPEED;
}

// Create a function to generate a random precipitation
int generate_precipitation() {
  return rand() % (MAX_PRECIPITATION - MIN_PRECIPITATION + 1) + MIN_PRECIPITATION;
}

// Create a function to print the weather conditions
void print_weather(Weather weather) {
  switch (weather.condition) {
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

  printf(", Temperature: %d degrees Celsius, Humidity: %d%%, Wind speed: %d km/h, Precipitation: %d mm\n", weather.temperature, weather.humidity, weather.wind_speed, weather.precipitation);
}

// Create a function to simulate the weather
void simulate_weather() {
  // Initialize the weather conditions
  Weather weather;

  // Generate the random weather conditions
  weather.condition = generate_weather_condition();
  weather.temperature = generate_temperature();
  weather.humidity = generate_humidity();
  weather.wind_speed = generate_wind_speed();
  weather.precipitation = generate_precipitation();

  // Print the initial weather conditions
  printf("Initial weather conditions:\n");
  print_weather(weather);

  // Simulate the weather for a period of time
  for (int i = 0; i < TIME_INTERVAL; i++) {
    // Update the weather conditions
    weather.condition = generate_weather_condition();
    weather.temperature = generate_temperature();
    weather.humidity = generate_humidity();
    weather.wind_speed = generate_wind_speed();
    weather.precipitation = generate_precipitation();

    // Print the updated weather conditions
    printf("Updated weather conditions at time %d:\n", i + 1);
    print_weather(weather);
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Simulate the weather
  simulate_weather();

  return 0;
}