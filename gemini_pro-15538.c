//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

// Declare the weather types
enum weather {CLEAR, CLOUDY, RAINY, STORMY};

// Declare the global variables
int current_weather;
int temperature;
int humidity;

// Initialize the global variables
void initialize_global_variables() {
  current_weather = CLEAR;
  temperature = 20;
  humidity = 50;
}

// Update the weather
void update_weather() {
  // Get a random number between 0 and 3
  int random_number = rand() % 4;

  // Update the weather based on the random number
  switch (random_number) {
    case 0:
      current_weather = CLEAR;
      break;
    case 1:
      current_weather = CLOUDY;
      break;
    case 2:
      current_weather = RAINY;
      break;
    case 3:
      current_weather = STORMY;
      break;
  }
}

// Update the temperature
void update_temperature() {
  // Get a random number between -10 and 10
  int random_number = rand() % 21 - 10;

  // Update the temperature based on the random number
  temperature += random_number;
}

// Update the humidity
void update_humidity() {
  // Get a random number between -10 and 10
  int random_number = rand() % 21 - 10;

  // Update the humidity based on the random number
  humidity += random_number;
}

// Print the weather report
void print_weather_report() {
  // Print the current weather
  switch (current_weather) {
    case CLEAR:
      printf("The current weather is clear.\n");
      break;
    case CLOUDY:
      printf("The current weather is cloudy.\n");
      break;
    case RAINY:
      printf("The current weather is rainy.\n");
      break;
    case STORMY:
      printf("The current weather is stormy.\n");
      break;
  }

  // Print the temperature
  printf("The current temperature is %d degrees Celsius.\n", temperature);

  // Print the humidity
  printf("The current humidity is %d percent.\n", humidity);
}

// Main function
int main() {
  // Initialize the global variables
  initialize_global_variables();

  // Update the weather, temperature, and humidity
  update_weather();
  update_temperature();
  update_humidity();

  // Print the weather report
  print_weather_report();

  return 0;
}