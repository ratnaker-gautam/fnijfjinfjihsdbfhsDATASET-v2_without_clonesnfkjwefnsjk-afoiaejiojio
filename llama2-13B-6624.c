//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_TEMP 30
#define MIN_TEMP -20

// Define the weather conditions
#define CLEAR 0
#define RAIN 1
#define THUNDERSTORM 2
#define FOG 3
#define SNOW 4

// Define the weather variables
int weather = CLEAR;
int temperature = 20;
int humidity = 60;
int windSpeed = 5;

// Function to generate a random weather condition
void generateWeather() {
  int random = rand() % 5;
  switch (random) {
    case 0:
      weather = CLEAR;
      break;
    case 1:
      weather = RAIN;
      break;
    case 2:
      weather = THUNDERSTORM;
      break;
    case 3:
      weather = FOG;
      break;
    case 4:
      weather = SNOW;
      break;
    default:
      weather = CLEAR;
      break;
  }
}

// Function to print the weather report
void printWeatherReport() {
  printf("Weather Report for Today:\n");
  switch (weather) {
    case CLEAR:
      printf("Clear Skies and Sunny\n");
      break;
    case RAIN:
      printf("Rainy with a High Chance of Puddles\n");
      break;
    case THUNDERSTORM:
      printf("Thunderstorm with Heavy Rain and Strong Winds\n");
      break;
    case FOG:
      printf("Foggy with Low Visibility\n");
      break;
    case SNOW:
      printf("Snowy with Heavy Flakes and Breezy Conditions\n");
      break;
    default:
      printf("Clear Skies and Sunny\n");
      break;
  }
  printf("Temperature: %d\n", temperature);
  printf("Humidity: %d\n", humidity);
  printf("Wind Speed: %d\n", windSpeed);
}

int main() {
  srand(time(NULL));  // Seed the random number generator

  // Generate the weather condition
  generateWeather();

  // Print the weather report
  printWeatherReport();

  // Print the current temperature
  printf("Current Temperature: %d\n", temperature);

  // Print the current humidity
  printf("Current Humidity: %d\n", humidity);

  // Print the current wind speed
  printf("Current Wind Speed: %d\n", windSpeed);

  return 0;
}