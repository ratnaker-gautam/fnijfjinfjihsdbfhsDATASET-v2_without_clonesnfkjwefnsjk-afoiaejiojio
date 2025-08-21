//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather types
#define SUNNY 1
#define RAINY 2
#define SNOWY 3
#define STORMY 4

// Define the temperature range
#define MIN_TEMP 0
#define MAX_TEMP 100

// Define the humidity range
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

// Declare the weather structure
typedef struct {
  int type;
  int temperature;
  int humidity;
} Weather;

// Generate a random weather condition
Weather generate_weather() {
  // Create a new weather structure
  Weather weather;

  // Generate a random weather type
  weather.type = rand() % 4 + 1;

  // Generate a random temperature
  weather.temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;

  // Generate a random humidity
  weather.humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;

  // Return the weather structure
  return weather;
}

// Print the weather condition
void print_weather(Weather weather) {
  // Print the weather type
  switch (weather.type) {
  case SUNNY:
    printf("Sunny");
    break;
  case RAINY:
    printf("Rainy");
    break;
  case SNOWY:
    printf("Snowy");
    break;
  case STORMY:
    printf("Stormy");
    break;
  }

  // Print the temperature
  printf(", Temperature: %d degrees Celsius", weather.temperature);

  // Print the humidity
  printf(", Humidity: %d%%", weather.humidity);
}

// Main function
int main() {
  // Set the random seed
  srand(time(NULL));

  // Generate a random weather condition
  Weather weather = generate_weather();

  // Print the weather condition
  print_weather(weather);

  return 0;
}