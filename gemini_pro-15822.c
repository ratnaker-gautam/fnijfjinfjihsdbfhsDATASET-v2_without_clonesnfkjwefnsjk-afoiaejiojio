//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: invasive
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

// Define the weather types
#define SUNNY 0
#define CLOUDY 1
#define RAINING 2
#define SNOWING 3

// Define the probabilities of each weather type
#define SUNNY_PROB 0.5
#define CLOUDY_PROB 0.25
#define RAINING_PROB 0.15
#define SNOWING_PROB 0.1

// Define the minimum and maximum temperatures for each weather type
#define SUNNY_MIN_TEMP 20
#define SUNNY_MAX_TEMP 30
#define CLOUDY_MIN_TEMP 15
#define CLOUDY_MAX_TEMP 25
#define RAINING_MIN_TEMP 10
#define RAINING_MAX_TEMP 20
#define SNOWING_MIN_TEMP 0
#define SNOWING_MAX_TEMP 10

// Generate a random weather type
int get_weather_type() {
  double r = (double)rand() / (double)RAND_MAX;
  if (r < SUNNY_PROB) {
    return SUNNY;
  } else if (r < SUNNY_PROB + CLOUDY_PROB) {
    return CLOUDY;
  } else if (r < SUNNY_PROB + CLOUDY_PROB + RAINING_PROB) {
    return RAINING;
  } else {
    return SNOWING;
  }
}

// Generate a random temperature for the given weather type
int get_temperature(int weather_type) {
  int min_temp, max_temp;
  switch (weather_type) {
    case SUNNY:
      min_temp = SUNNY_MIN_TEMP;
      max_temp = SUNNY_MAX_TEMP;
      break;
    case CLOUDY:
      min_temp = CLOUDY_MIN_TEMP;
      max_temp = CLOUDY_MAX_TEMP;
      break;
    case RAINING:
      min_temp = RAINING_MIN_TEMP;
      max_temp = RAINING_MAX_TEMP;
      break;
    case SNOWING:
      min_temp = SNOWING_MIN_TEMP;
      max_temp = SNOWING_MAX_TEMP;
      break;
  }
  return min_temp + (rand() % (max_temp - min_temp + 1));
}

// Generate a random range from the given range bounds
int rand_range(int min, int max)
{
    int range = (max - min) + 1;
    int rand_num = rand() % range;
    return (min + rand_num);
}

// Print the weather forecast
void print_weather_forecast(int weather_type, int temperature) {
  switch (weather_type) {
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
  printf("The temperature is %d degrees Celsius.\n", temperature);
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random weather forecast
  int weather_type = get_weather_type();
  int temperature = get_temperature(weather_type);
  int MAX_AVG_WIND_SPEED=25;
  int MIN_AVG_WIND_SPEED=5;
  double avg_wind_speed;
  int humidity_range_min=20;
  int humidity_range_max=80;
  int humidity;

  avg_wind_speed=rand_range(MIN_AVG_WIND_SPEED,MAX_AVG_WIND_SPEED);
  humidity=rand_range(humidity_range_min,humidity_range_max);

  // Print the weather forecast
  print_weather_forecast(weather_type, temperature);
  printf("\nWind:\n");
  printf("Average wind speed: %f m/s\n", avg_wind_speed);
  printf("Relative Humidity: %d %%", humidity);

  return 0;
}