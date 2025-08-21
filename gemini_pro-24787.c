//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define weather types
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define STORMY 3

// Define temperature ranges
#define MIN_TEMP 0
#define MAX_TEMP 100

// Define wind speed ranges
#define MIN_WIND 0
#define MAX_WIND 100

// Define precipitation ranges
#define MIN_PRECIP 0
#define MAX_PRECIP 100

// Define time units
#define HOUR 1
#define DAY 24

// Define number of days to simulate
#define NUM_DAYS 30

// Declare weather data structure
typedef struct Weather {
  int type;
  int temp;
  int wind;
  int precip;
} Weather;

// Declare function to generate random weather data
Weather generate_weather() {
  Weather weather;

  // Generate random weather type
  weather.type = rand() % 4;

  // Generate random temperature
  weather.temp = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;

  // Generate random wind speed
  weather.wind = rand() % (MAX_WIND - MIN_WIND + 1) + MIN_WIND;

  // Generate random precipitation
  weather.precip = rand() % (MAX_PRECIP - MIN_PRECIP + 1) + MIN_PRECIP;

  return weather;
}

// Declare function to print weather data
void print_weather(Weather weather) {
  // Print weather type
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

  // Print temperature
  printf(", Temp: %d°C", weather.temp);

  // Print wind speed
  printf(", Wind: %dkm/h", weather.wind);

  // Print precipitation
  printf(", Precip: %dmm", weather.precip);

  // Print newline
  printf("\n");
}

// Declare function to simulate weather
void simulate_weather() {
  // Initialize random seed
  srand(time(NULL));

  // Create array to store weather data
  Weather weather_data[NUM_DAYS];

  // Generate weather data for each day
  for (int i = 0; i < NUM_DAYS; i++) {
    weather_data[i] = generate_weather();
  }

  // Print weather data
  for (int i = 0; i < NUM_DAYS; i++) {
    printf("Day %d: ", i + 1);
    print_weather(weather_data[i]);
  }
}

// Main function
int main() {
  // Simulate weather
  simulate_weather();

  return 0;
}