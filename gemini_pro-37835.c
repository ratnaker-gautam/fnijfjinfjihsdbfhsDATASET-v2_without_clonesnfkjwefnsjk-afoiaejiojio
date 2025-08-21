//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Define the types of weather
typedef enum {
  SUNNY,
  CLOUDY,
  RAINING,
  SNOWING,
} weather_type;

// Define the structure of a weather forecast
typedef struct {
  weather_type type;
  double temperature;
  double humidity;
  double wind_speed;
} weather_forecast;

// Generate a random weather forecast
weather_forecast generate_weather_forecast() {
  weather_forecast forecast;

  // Randomly select a weather type
  forecast.type = rand() % 4;

  // Randomly generate a temperature between -20 and 40 degrees Celsius
  forecast.temperature = -20 + (40 + 20) * ((double)rand() / RAND_MAX);

  // Randomly generate a humidity between 0 and 100 percent
  forecast.humidity = (100) * ((double)rand() / RAND_MAX);

  // Randomly generate a wind speed between 0 and 100 kilometers per hour
  forecast.wind_speed = (100) * ((double)rand() / RAND_MAX);

  return forecast;
}

// Print a weather forecast
void print_weather_forecast(weather_forecast forecast) {
  switch (forecast.type) {
    case SUNNY:
      printf("The weather is sunny.\n");
      break;
    case CLOUDY:
      printf("The weather is cloudy.\n");
      break;
    case RAINING:
      printf("The weather is raining.\n");
      break;
    case SNOWING:
      printf("The weather is snowing.\n");
      break;
  }

  printf("The temperature is %.1f degrees Celsius.\n", forecast.temperature);
  printf("The humidity is %.1f percent.\n", forecast.humidity);
  printf("The wind speed is %.1f kilometers per hour.\n", forecast.wind_speed);
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Generate a random weather forecast
  weather_forecast forecast = generate_weather_forecast();

  // Print the weather forecast
  print_weather_forecast(forecast);

  return 0;
}