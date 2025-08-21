//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define SNOWY 3

// Define the temperature range
#define MIN_TEMP -10
#define MAX_TEMP 40

// Define the humidity range
#define MIN_HUMIDITY 10
#define MAX_HUMIDITY 90

// Define the wind speed range
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 100

// Define the precipitation range
#define MIN_PRECIPITATION 0
#define MAX_PRECIPITATION 100

// Define the number of days to simulate
#define NUM_DAYS 30

// Generate a random number between min and max
int rand_range(int min, int max) {
  return rand() % (max - min + 1) + min;
}

// Simulate the weather for a single day
void simulate_day(int *weather, int *temp, int *humidity, int *wind_speed, int *precipitation) {
  // Generate a random weather condition
  *weather = rand_range(SUNNY, SNOWY);

  // Generate a random temperature
  *temp = rand_range(MIN_TEMP, MAX_TEMP);

  // Generate a random humidity
  *humidity = rand_range(MIN_HUMIDITY, MAX_HUMIDITY);

  // Generate a random wind speed
  *wind_speed = rand_range(MIN_WIND_SPEED, MAX_WIND_SPEED);

  // Generate a random precipitation
  *precipitation = rand_range(MIN_PRECIPITATION, MAX_PRECIPITATION);
}

// Print the weather report for a single day
void print_report(int weather, int temp, int humidity, int wind_speed, int precipitation) {
  switch (weather) {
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

  printf(" | Temp: %d°C", temp);
  printf(" | Humidity: %d%%", humidity);
  printf(" | Wind speed: %d km/h", wind_speed);
  printf(" | Precipitation: %d mm", precipitation);
  printf("\n");
}

// Simulate the weather for multiple days
void simulate_weather(int num_days) {
  int weather[num_days];
  int temp[num_days];
  int humidity[num_days];
  int wind_speed[num_days];
  int precipitation[num_days];

  // Seed the random number generator
  srand(time(NULL));

  // Simulate the weather for each day
  for (int i = 0; i < num_days; i++) {
    simulate_day(&weather[i], &temp[i], &humidity[i], &wind_speed[i], &precipitation[i]);
  }

  // Print the weather report for each day
  for (int i = 0; i < num_days; i++) {
    print_report(weather[i], temp[i], humidity[i], wind_speed[i], precipitation[i]);
  }
}

int main() {
  // Simulate the weather for 30 days
  simulate_weather(NUM_DAYS);

  return 0;
}