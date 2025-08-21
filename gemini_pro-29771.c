//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather types
#define SUNNY 0
#define RAINY 1
#define SNOWY 2
#define STORMY 3

// Create a function to generate a random weather type
int generate_weather() {
  int weather_type;

  // Get a random number between 0 and 3
  weather_type = rand() % 4;

  return weather_type;
}

// Create a function to print the weather type
void print_weather(int weather_type) {
  switch (weather_type) {
    case SUNNY:
      printf("The weather is sunny.\n");
      break;
    case RAINY:
      printf("The weather is rainy.\n");
      break;
    case SNOWY:
      printf("The weather is snowy.\n");
      break;
    case STORMY:
      printf("The weather is stormy.\n");
      break;
    default:
      printf("The weather is unknown.\n");
      break;
  }
}

// Create a function to simulate the weather
void simulate_weather() {
  int weather_type;

  // Generate a random weather type
  weather_type = generate_weather();

  // Print the weather type
  print_weather(weather_type);
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Simulate the weather 10 times
  for (int i = 0; i < 10; i++) {
    simulate_weather();
  }

  return 0;
}