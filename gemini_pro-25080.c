//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Weather types
#define SUNNY 0
#define RAINY 1
#define SNOWY 2
#define WINDY 3
#define STORMY 4

// Temperature range
#define MIN_TEMP -10
#define MAX_TEMP 40

// Wind speed range
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 100

// Humidity range
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

// Time step (in hours)
#define TIME_STEP 1

// Initialize the random number generator
void init_rand() {
  srand(time(NULL));
}

// Get a random number between min and max
int get_rand(int min, int max) {
  return min + rand() % (max - min + 1);
}

// Get a random weather type
int get_weather_type() {
  return get_rand(SUNNY, STORMY);
}

// Get a random temperature
int get_temperature() {
  return get_rand(MIN_TEMP, MAX_TEMP);
}

// Get a random wind speed
int get_wind_speed() {
  return get_rand(MIN_WIND_SPEED, MAX_WIND_SPEED);
}

// Get a random humidity
int get_humidity() {
  return get_rand(MIN_HUMIDITY, MAX_HUMIDITY);
}

// Simulate the weather for a given number of days
void simulate_weather(int num_days) {
  // Initialize the weather data
  int weather_type = get_weather_type();
  int temperature = get_temperature();
  int wind_speed = get_wind_speed();
  int humidity = get_humidity();

  // Print the initial weather conditions
  printf("Initial weather conditions:\n");
  printf("Weather type: %d\n", weather_type);
  printf("Temperature: %d\n", temperature);
  printf("Wind speed: %d\n", wind_speed);
  printf("Humidity: %d\n", humidity);

  // Simulate the weather for num_days days
  for (int i = 0; i < num_days; i++) {
    // Update the weather data
    weather_type = get_weather_type();
    temperature = get_temperature();
    wind_speed = get_wind_speed();
    humidity = get_humidity();

    // Print the updated weather conditions
    printf("\nWeather conditions for day %d:\n", i + 1);
    printf("Weather type: %d\n", weather_type);
    printf("Temperature: %d\n", temperature);
    printf("Wind speed: %d\n", wind_speed);
    printf("Humidity: %d\n", humidity);
  }
}

// Main function
int main() {
  // Initialize the random number generator
  init_rand();

  // Simulate the weather for 10 days
  simulate_weather(10);

  return 0;
}