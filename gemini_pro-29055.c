//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define some happy colors
#define COLOR_HAPPY "\x1B[32m"
#define COLOR_TOO_HOT "\x1B[31m"
#define COLOR_TOO_COLD "\x1B[34m"
#define COLOR_JUST_RIGHT "\x1B[33m"
#define COLOR_RESET "\x1B[0m"

// Define the temperature range
#define MIN_TEMP 0
#define MAX_TEMP 100

// Define the temperature comfort zone
#define COMFORT_ZONE_MIN 18
#define COMFORT_ZONE_MAX 25

// Get a random temperature
int get_temperature() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random temperature between MIN_TEMP and MAX_TEMP
  int temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;

  return temperature;
}

// Print the temperature in a happy color
void print_temperature(int temperature) {
  // Check if the temperature is too hot, too cold, or just right
  if (temperature > COMFORT_ZONE_MAX) {
    printf(COLOR_TOO_HOT "Ouch! It's too hot! %d degrees\n" COLOR_RESET, temperature);
  } else if (temperature < COMFORT_ZONE_MIN) {
    printf(COLOR_TOO_COLD "Brrr! It's too cold! %d degrees\n" COLOR_RESET, temperature);
  } else {
    printf(COLOR_JUST_RIGHT "Ah, it's just right! %d degrees\n" COLOR_RESET, temperature);
  }
}

// Main function
int main() {
  // Get the current temperature
  int temperature = get_temperature();

  // Print the temperature
  print_temperature(temperature);

  return 0;
}