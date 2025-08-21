//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather types
enum weather_type {
  SUNNY,
  CLOUDY,
  RAINY,
  STORMY
};

// Define the weather data structure
struct weather {
  enum weather_type type;
  int temperature;
  int humidity;
  int wind_speed;
};

// Generate a random weather forecast
struct weather generate_weather(void) {
  struct weather weather;

  // Set the weather type
  weather.type = rand() % 4;

  // Set the temperature
  weather.temperature = (rand() % 30) + 10;

  // Set the humidity
  weather.humidity = (rand() % 50) + 20;

  // Set the wind speed
  weather.wind_speed = (rand() % 20) + 5;

  return weather;
}

// Print the weather forecast
void print_weather(struct weather weather) {
  switch (weather.type) {
    case SUNNY:
      printf("Sunny: ");
      break;
    case CLOUDY:
      printf("Cloudy: ");
      break;
    case RAINY:
      printf("Rainy: ");
      break;
    case STORMY:
      printf("Stormy: ");
      break;
  }

  printf("Temperature: %d degrees Celsius\n", weather.temperature);
  printf("Humidity: %d%%\n", weather.humidity);
  printf("Wind speed: %d km/h\n\n", weather.wind_speed);
}

// Main function
int main(void) {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random weather forecast
  struct weather weather = generate_weather();

  // Print the weather forecast
  print_weather(weather);

  return 0;
}