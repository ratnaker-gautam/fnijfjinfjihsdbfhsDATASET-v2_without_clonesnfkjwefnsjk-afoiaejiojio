//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define weather conditions and their probabilities
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define STORMY 3
int probabilities[] = {40, 30, 20, 10};

// Function to generate a random weather condition
int getWeather() {
  int totalProbability = 0;
  for (int i = 0; i < 4; i++) {
    totalProbability += probabilities[i];
  }
  int randomNum = rand() % totalProbability;
  int weatherCondition = 0;
  while (randomNum >= probabilities[weatherCondition]) {
    randomNum -= probabilities[weatherCondition];
    weatherCondition++;
  }
  return weatherCondition;
}

// Function to print the weather forecast
void printForecast(int weather) {
  switch (weather) {
    case SUNNY:
      printf("The forecast for today is sunny. Enjoy the sunshine!\n");
      break;
    case CLOUDY:
      printf("The forecast for today is cloudy. Don't forget your umbrella!\n");
      break;
    case RAINY:
      printf("The forecast for today is rainy. Prepare for some wet weather!\n");
      break;
    case STORMY:
      printf("The forecast for today is stormy. Stay indoors and stay safe!\n");
      break;
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random weather condition
  int weather = getWeather();

  // Print the weather forecast
  printForecast(weather);

  return 0;
}