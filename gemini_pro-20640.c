//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
typedef enum {
  SUNNY,
  CLOUDY,
  RAIN,
  SNOW
} WeatherCondition;

// Define the temperature range
#define MIN_TEMP -20
#define MAX_TEMP 40

// Define the wind speed range
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 100

// Generate a random weather condition
WeatherCondition generate_weather_condition() {
  int random_number = rand() % 4;

  switch (random_number) {
    case 0:
      return SUNNY;
    case 1:
      return CLOUDY;
    case 2:
      return RAIN;
    case 3:
      return SNOW;
    default:
      return SUNNY;
  }
}

// Generate a random temperature
int generate_temperature() {
  return (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;
}

// Generate a random wind speed
int generate_wind_speed() {
  return (rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1)) + MIN_WIND_SPEED;
}

// Print the weather forecast
void print_weather_forecast(WeatherCondition weather_condition, int temperature, int wind_speed) {
  switch (weather_condition) {
    case SUNNY:
      printf("The weather is sunny.\n");
      break;
    case CLOUDY:
      printf("The weather is cloudy.\n");
      break;
    case RAIN:
      printf("The weather is rainy.\n");
      break;
    case SNOW:
      printf("The weather is snowy.\n");
      break;
  }

  printf("The temperature is %d degrees Celsius.\n", temperature);
  printf("The wind speed is %d kilometers per hour.\n", wind_speed);
}

// Main function
int main() {
  // Initialize the random seed
  srand(time(NULL));

  // Generate a random weather condition, temperature, and wind speed
  WeatherCondition weather_condition = generate_weather_condition();
  int temperature = generate_temperature();
  int wind_speed = generate_wind_speed();

  // Print the weather forecast
  print_weather_forecast(weather_condition, temperature, wind_speed);

  return 0;
}