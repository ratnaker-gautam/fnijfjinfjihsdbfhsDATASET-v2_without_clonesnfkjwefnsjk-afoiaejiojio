//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Predefined weather conditions
#define SUNNY 1
#define CLOUDY 2
#define RAINY 3
#define SNOWY 4

// Global variables
int weatherCondition;
int temperature;
int humidity;

// Function to generate a random weather condition
int generateWeatherCondition() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random number between 1 and 4
  int randomNumber = rand() % 4 + 1;

  // Return the weather condition
  return randomNumber;
}

// Function to generate a random temperature
int generateTemperature() {
  // Generate a random number between -20 and 40
  int randomNumber = rand() % 61 - 20;

  // Return the temperature
  return randomNumber;
}

// Function to generate a random humidity
int generateHumidity() {
  // Generate a random number between 0 and 100
  int randomNumber = rand() % 101;

  // Return the humidity
  return randomNumber;
}

// Function to print the weather report
void printWeatherReport() {
  // Print the weather condition
  switch (weatherCondition) {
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

  // Print the temperature
  printf("The temperature is %d degrees Celsius.\n", temperature);

  // Print the humidity
  printf("The humidity is %d%%.\n", humidity);
}

// Main function
int main() {
  // Generate a random weather condition
  weatherCondition = generateWeatherCondition();

  // Generate a random temperature
  temperature = generateTemperature();

  // Generate a random humidity
  humidity = generateHumidity();

  // Print the weather report
  printWeatherReport();

  return 0;
}