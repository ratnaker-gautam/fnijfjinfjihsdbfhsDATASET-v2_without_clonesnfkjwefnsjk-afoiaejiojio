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
#define MAX_TEMP 40

// Define the humidity range
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

// Define the wind speed range
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 100

// Define the time increment
#define TIME_INCREMENT 1

// Generate a random weather condition
int generate_weather_condition() {
  return rand() % 4;
}

// Generate a random temperature
int generate_temperature() {
  return (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;
}

// Generate a random humidity
int generate_humidity() {
  return (rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1)) + MIN_HUMIDITY;
}

// Generate a random wind speed
int generate_wind_speed() {
  return (rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1)) + MIN_WIND_SPEED;
}

// Print the weather report
void print_weather_report(int weather_condition, int temperature, int humidity, int wind_speed) {
  switch (weather_condition) {
    case SUNNY:
      printf("The weather is sunny.\n");
      break;
    case CLOUDY:
      printf("The weather is cloudy.\n");
      break;
    case RAINY:
      printf("The weather is rainy.\n");
      break;
    case STORMY:
      printf("The weather is stormy.\n");
      break;
  }

  printf("The temperature is %d degrees Celsius.\n", temperature);
  printf("The humidity is %d%%.\n", humidity);
  printf("The wind speed is %d km/h.\n", wind_speed);
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Generate the initial weather conditions
  int weather_condition = generate_weather_condition();
  int temperature = generate_temperature();
  int humidity = generate_humidity();
  int wind_speed = generate_wind_speed();

  // Print the initial weather report
  print_weather_report(weather_condition, temperature, humidity, wind_speed);

  // Simulate the weather for 24 hours
  for (int i = 0; i < 24; i++) {
    // Update the weather conditions
    weather_condition = generate_weather_condition();
    temperature = generate_temperature();
    humidity = generate_humidity();
    wind_speed = generate_wind_speed();

    // Print the weather report
    print_weather_report(weather_condition, temperature, humidity, wind_speed);

    // Wait for the next time increment
    sleep(TIME_INCREMENT);
  }

  return 0;
}