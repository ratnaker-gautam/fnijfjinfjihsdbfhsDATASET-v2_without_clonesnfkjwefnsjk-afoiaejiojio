//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: lively
#include <stdio.h>
#include <time.h>
#include <stdlib.h>

// Define the weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINING 2
#define SNOWING 3

// Define the temperature range
#define MIN_TEMP 0
#define MAX_TEMP 100

// Function to generate a random weather condition
int random_weather() {
  return rand() % 4;
}

// Function to generate a random temperature
int random_temp() {
  return rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
}

// Function to print the weather conditions
void print_weather(int weather, int temp) {
  switch (weather) {
    case SUNNY:
      printf("The weather is sunny and a lovely %d degrees.\n", temp);
      break;
    case CLOUDY:
      printf("The weather is cloudy and a mild %d degrees.\n", temp);
      break;
    case RAINING:
      printf("The weather is rainy and a chilly %d degrees.\n", temp);
      break;
    case SNOWING:
      printf("The weather is snowy and a frosty %d degrees.\n", temp);
      break;
  }
}

int main() {
  // Initialize the random seed
  srand(time(NULL));

  // Generate a random weather condition and temperature
  int weather = random_weather();
  int temp = random_temp();

  // Print the weather conditions
  print_weather(weather, temp);

  return 0;
}