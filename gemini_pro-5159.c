//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: safe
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
#define MAX_TEMP 40

// Define the humidity range
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

// Define the wind speed range
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 100

// Define the pressure range
#define MIN_PRESSURE 980
#define MAX_PRESSURE 1040

// Define the time range
#define MIN_TIME 0
#define MAX_TIME 24

// Define the number of weather conditions
#define NUM_WEATHER_CONDITIONS 4

// Define the number of time steps
#define NUM_TIME_STEPS 100

// Create a struct to store the weather data
typedef struct {
  int condition;
  int temperature;
  int humidity;
  int wind_speed;
  int pressure;
  int time;
} weather_data;

// Create a function to generate random weather data
weather_data generate_weather_data() {
  // Generate a random weather condition
  int condition = rand() % NUM_WEATHER_CONDITIONS;

  // Generate a random temperature
  int temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;

  // Generate a random humidity
  int humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;

  // Generate a random wind speed
  int wind_speed = rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1) + MIN_WIND_SPEED;

  // Generate a random pressure
  int pressure = rand() % (MAX_PRESSURE - MIN_PRESSURE + 1) + MIN_PRESSURE;

  // Generate a random time
  int time = rand() % (MAX_TIME - MIN_TIME + 1) + MIN_TIME;

  // Create a weather data struct
  weather_data weather_data = {condition, temperature, humidity, wind_speed, pressure, time};

  // Return the weather data struct
  return weather_data;
}

// Create a function to print the weather data
void print_weather_data(weather_data weather_data) {
  // Print the weather condition
  switch (weather_data.condition) {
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
  default:
    printf("Invalid weather condition");
    break;
  }

  // Print the temperature
  printf("Temperature: %d degrees Celsius", weather_data.temperature);

  // Print the humidity
  printf("Humidity: %d%%", weather_data.humidity);

  // Print the wind speed
  printf("Wind speed: %d km/h", weather_data.wind_speed);

  // Print the pressure
  printf("Pressure: %d hPa", weather_data.pressure);

  // Print the time
  printf("Time: %d hours", weather_data.time);

  // Print a newline
  printf("\n");
}

// Create a function to simulate the weather
void simulate_weather() {
  // Create an array of weather data
  weather_data weather_data[NUM_TIME_STEPS];

  // Generate random weather data for each time step
  for (int i = 0; i < NUM_TIME_STEPS; i++) {
    weather_data[i] = generate_weather_data();
  }

  // Print the weather data for each time step
  for (int i = 0; i < NUM_TIME_STEPS; i++) {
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