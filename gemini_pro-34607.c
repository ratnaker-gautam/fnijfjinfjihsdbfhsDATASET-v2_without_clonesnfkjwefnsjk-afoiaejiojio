//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define SNOWY 3

// Define the temperature range
#define MIN_TEMP -20
#define MAX_TEMP 40

// Define the humidity range
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

// Define the wind speed range
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 100

// Define the precipitation range
#define MIN_PRECIPITATION 0
#define MAX_PRECIPITATION 100

// Define the time step
#define TIME_STEP 1

// Define the number of days to simulate
#define NUM_DAYS 10

// Create a struct to store the weather data
typedef struct {
  int condition;
  int temperature;
  int humidity;
  int wind_speed;
  int precipitation;
} WeatherData;

// Create a function to generate random weather data
WeatherData generate_weather_data() {
  WeatherData weather;

  // Generate a random weather condition
  weather.condition = rand() % 4;

  // Generate a random temperature
  weather.temperature = MIN_TEMP + (rand() % (MAX_TEMP - MIN_TEMP + 1));

  // Generate a random humidity
  weather.humidity = MIN_HUMIDITY + (rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1));

  // Generate a random wind speed
  weather.wind_speed = MIN_WIND_SPEED + (rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1));

  // Generate a random precipitation
  weather.precipitation = MIN_PRECIPITATION + (rand() % (MAX_PRECIPITATION - MIN_PRECIPITATION + 1));

  return weather;
}

// Create a function to print the weather data
void print_weather_data(WeatherData weather) {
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
    case SNOWY:
      printf("Snowy");
      break;
  }

  printf(", Temperature: %d degrees Celsius, Humidity: %d%%, Wind Speed: %d km/h, Precipitation: %d mm\n", weather.temperature, weather.humidity, weather.wind_speed, weather.precipitation);
}

// Create a function to simulate the weather
void simulate_weather() {
  // Create an array to store the weather data
  WeatherData weather_data[NUM_DAYS];

  // Generate random weather data for each day
  for (int i = 0; i < NUM_DAYS; i++) {
    weather_data[i] = generate_weather_data();
  }

  // Print the weather data for each day
  for (int i = 0; i < NUM_DAYS; i++) {
    printf("Day %d: ", i + 1);
    print_weather_data(weather_data[i]);
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Simulate the weather
  simulate_weather();

  return 0;
}