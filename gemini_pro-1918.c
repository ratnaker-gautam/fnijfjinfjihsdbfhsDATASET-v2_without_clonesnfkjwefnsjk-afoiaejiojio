//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define weather types
#define SUNNY 1
#define CLOUDY 2
#define RAINY 3
#define SNOWY 4

// Define temperature ranges
#define MIN_TEMP -20
#define MAX_TEMP 40

// Define humidity ranges
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

// Define wind speed ranges
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 100

// Define cloud cover ranges
#define MIN_CLOUD_COVER 0
#define MAX_CLOUD_COVER 100

// Define precipitation ranges
#define MIN_PRECIPITATION 0
#define MAX_PRECIPITATION 100

// Generate a random number between min and max
int random_range(int min, int max) {
  return min + (rand() % (max - min + 1));
}

// Generate a random weather type
int random_weather() {
  int weather_type = random_range(SUNNY, SNOWY);
  return weather_type;
}

// Generate a random temperature
int random_temperature() {
  int temperature = random_range(MIN_TEMP, MAX_TEMP);
  return temperature;
}

// Generate a random humidity
int random_humidity() {
  int humidity = random_range(MIN_HUMIDITY, MAX_HUMIDITY);
  return humidity;
}

// Generate a random wind speed
int random_wind_speed() {
  int wind_speed = random_range(MIN_WIND_SPEED, MAX_WIND_SPEED);
  return wind_speed;
}

// Generate a random cloud cover
int random_cloud_cover() {
  int cloud_cover = random_range(MIN_CLOUD_COVER, MAX_CLOUD_COVER);
  return cloud_cover;
}

// Generate a random precipitation
int random_precipitation() {
  int precipitation = random_range(MIN_PRECIPITATION, MAX_PRECIPITATION);
  return precipitation;
}

// Print the weather forecast
void print_weather_forecast(int weather_type, int temperature, int humidity, int wind_speed, int cloud_cover, int precipitation) {
  printf("Weather Forecast:\n");
  printf("-----------------\n");
  printf("Weather Type: ");
  switch (weather_type) {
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
  printf("Temperature: %d degrees Celsius\n", temperature);
  printf("Humidity: %d%%\n", humidity);
  printf("Wind Speed: %d km/h\n", wind_speed);
  printf("Cloud Cover: %d%%\n", cloud_cover);
  printf("Precipitation: %d mm\n", precipitation);
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Generate a random weather forecast
  int weather_type = random_weather();
  int temperature = random_temperature();
  int humidity = random_humidity();
  int wind_speed = random_wind_speed();
  int cloud_cover = random_cloud_cover();
  int precipitation = random_precipitation();

  // Print the weather forecast
  print_weather_forecast(weather_type, temperature, humidity, wind_speed, cloud_cover, precipitation);

  return 0;
}