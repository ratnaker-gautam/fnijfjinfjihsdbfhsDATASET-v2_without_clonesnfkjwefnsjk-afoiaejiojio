//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather types
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define STORMY 3

// Define the temperature range
#define MIN_TEMP -20
#define MAX_TEMP 40

// Define the wind speed range
#define MIN_WIND 0
#define MAX_WIND 100

// Define the humidity range
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

// Create a struct to store the weather data
typedef struct weather {
  int type;
  int temperature;
  int wind_speed;
  int humidity;
} weather_t;

// Create a function to generate a random weather struct
weather_t generate_weather() {
  // Create a new weather struct
  weather_t weather;

  // Generate a random weather type
  weather.type = rand() % 4;

  // Generate a random temperature
  weather.temperature = (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;

  // Generate a random wind speed
  weather.wind_speed = (rand() % (MAX_WIND - MIN_WIND + 1)) + MIN_WIND;

  // Generate a random humidity
  weather.humidity = (rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1)) + MIN_HUMIDITY;

  // Return the weather struct
  return weather;
}

// Create a function to print the weather data
void print_weather(weather_t weather) {
  // Print the weather type
  switch (weather.type) {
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

  // Print the temperature
  printf(", Temperature: %d degrees Celsius", weather.temperature);

  // Print the wind speed
  printf(", Wind speed: %d km/h", weather.wind_speed);

  // Print the humidity
  printf(", Humidity: %d%%", weather.humidity);

  // Print a newline
  printf("\n");
}

// Create a main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random weather struct
  weather_t weather = generate_weather();

  // Print the weather data
  print_weather(weather);

  // Return 0
  return 0;
}