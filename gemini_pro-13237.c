//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
typedef enum {
  SUNNY,
  CLOUDY,
  RAINY,
  SNOWY
} weather_condition_t;

// Define the temperature range
#define MIN_TEMP -20
#define MAX_TEMP 50

// Define the humidity range
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

// Define the wind speed range
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 100

// Generate a random weather condition
weather_condition_t get_random_weather_condition() {
  int random_number = rand() % 4;
  switch (random_number) {
    case 0:
      return SUNNY;
    case 1:
      return CLOUDY;
    case 2:
      return RAINY;
    case 3:
      return SNOWY;
    default:
      return SUNNY;
  }
}

// Generate a random temperature
int get_random_temperature() {
  return MIN_TEMP + (rand() % (MAX_TEMP - MIN_TEMP + 1));
}

// Generate a random humidity
int get_random_humidity() {
  return MIN_HUMIDITY + (rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1));
}

// Generate a random wind speed
int get_random_wind_speed() {
  return MIN_WIND_SPEED + (rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1));
}

// Print the weather report
void print_weather_report(weather_condition_t weather_condition, int temperature, int humidity, int wind_speed) {
  printf("Weather Report:\n");
  printf("  Weather Condition: ");
  switch (weather_condition) {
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
  printf("\n");
  printf("  Temperature: %d degrees Celsius\n", temperature);
  printf("  Humidity: %d%%\n", humidity);
  printf("  Wind Speed: %d km/h\n", wind_speed);
}

// Main function
int main() {
  srand(time(NULL));

  // Generate a random weather report
  weather_condition_t weather_condition = get_random_weather_condition();
  int temperature = get_random_temperature();
  int humidity = get_random_humidity();
  int wind_speed = get_random_wind_speed();

  // Print the weather report
  print_weather_report(weather_condition, temperature, humidity, wind_speed);

  return 0;
}