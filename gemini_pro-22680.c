//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef enum {
  SUNNY,
  CLOUDY,
  RAINY,
  SNOWY
} Weather;

typedef struct {
  Weather weather;
  int temperature;
  int humidity;
} Forecast;

void print_forecast(Forecast forecast) {
  switch (forecast.weather) {
    case SUNNY:
      printf("Sunny and %d degrees.\n", forecast.temperature);
      break;
    case CLOUDY:
      printf("Cloudy and %d degrees.\n", forecast.temperature);
      break;
    case RAINY:
      printf("Rainy and %d degrees.\n", forecast.temperature);
      break;
    case SNOWY:
      printf("Snowy and %d degrees.\n", forecast.temperature);
      break;
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create an array of forecasts
  Forecast forecasts[7];

  // Generate the forecasts
  for (int i = 0; i < 7; i++) {
    forecasts[i].weather = rand() % 4;
    forecasts[i].temperature = rand() % 30 + 10;
    forecasts[i].humidity = rand() % 100;
  }

  // Print the forecasts
  for (int i = 0; i < 7; i++) {
    print_forecast(forecasts[i]);
  }

  return 0;
}