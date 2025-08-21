//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: visionary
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
#define MAX_TEMP 50

// Define the wind speed range
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 100

// Define the humidity range
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

// Define the precipitation range
#define MIN_PRECIPITATION 0
#define MAX_PRECIPITATION 100

// Define the cloud cover range
#define MIN_CLOUD_COVER 0
#define MAX_CLOUD_COVER 100

// Define the number of days to simulate
#define NUM_DAYS 10

// Define the structure of a weather report
typedef struct {
  int weather_condition;
  int temperature;
  int wind_speed;
  int humidity;
  int precipitation;
  int cloud_cover;
} weather_report;

// Define the function to generate a random weather report
weather_report generate_weather_report() {
  weather_report report;

  // Generate a random weather condition
  report.weather_condition = rand() % 4;

  // Generate a random temperature
  report.temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;

  // Generate a random wind speed
  report.wind_speed = rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1) + MIN_WIND_SPEED;

  // Generate a random humidity
  report.humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;

  // Generate a random precipitation
  report.precipitation = rand() % (MAX_PRECIPITATION - MIN_PRECIPITATION + 1) + MIN_PRECIPITATION;

  // Generate a random cloud cover
  report.cloud_cover = rand() % (MAX_CLOUD_COVER - MIN_CLOUD_COVER + 1) + MIN_CLOUD_COVER;

  return report;
}

// Define the function to print a weather report
void print_weather_report(weather_report report) {
  switch (report.weather_condition) {
    case SUNNY:
      printf("The weather is sunny.\n");
      break;
    case CLOUDY:
      printf("The weather is cloudy.\n");
      break;
    case RAINY:
      printf("The weather is rainy.\n");
      break;
    case SNOWY:
      printf("The weather is snowy.\n");
      break;
  }

  printf("The temperature is %d degrees Fahrenheit.\n", report.temperature);
  printf("The wind speed is %d miles per hour.\n", report.wind_speed);
  printf("The humidity is %d percent.\n", report.humidity);
  printf("The precipitation is %d inches.\n", report.precipitation);
  printf("The cloud cover is %d percent.\n", report.cloud_cover);
}

// Define the main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a weather report for each day
  for (int i = 0; i < NUM_DAYS; i++) {
    weather_report report = generate_weather_report();
    print_weather_report(report);
    printf("\n");
  }

  return 0;
}