//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Declare constants
#define MAX_TEMP 40
#define MIN_TEMP 0
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0
#define MAX_WIND_SPEED 100
#define MIN_WIND_SPEED 0

// Declare structs
typedef struct weather {
  int temperature;
  int humidity;
  int windSpeed;
} weather;

// Declare functions
weather generateWeather();
void printWeather(weather weather);

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random weather
  weather weather = generateWeather();

  // Print the weather
  printWeather(weather);

  return 0;
}

// Function to generate a random weather
weather generateWeather() {
  weather weather;

  // Generate a random temperature
  weather.temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;

  // Generate a random humidity
  weather.humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;

  // Generate a random wind speed
  weather.windSpeed = rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1) + MIN_WIND_SPEED;

  return weather;
}

// Function to print the weather
void printWeather(weather weather) {
  printf("Temperature: %d degrees Fahrenheit\n", weather.temperature);
  printf("Humidity: %d%%\n", weather.humidity);
  printf("Wind speed: %d mph\n", weather.windSpeed);
}