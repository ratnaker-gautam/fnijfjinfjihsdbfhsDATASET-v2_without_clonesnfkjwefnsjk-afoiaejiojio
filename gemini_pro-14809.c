//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define TEMP_LOW_LIMIT 32
#define TEMP_HIGH_LIMIT 122
#define TEMP_UPDATE_INTERVAL 5

// Function prototypes
float generate_temperature();
void display_temperature(float temperature);
void check_temperature(float temperature);

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Generate and display the initial temperature
  float temperature = generate_temperature();
  display_temperature(temperature);

  // Monitor the temperature and update accordingly
  while (1) {
    // Generate a new temperature
    temperature = generate_temperature();

    // Check the temperature and display any warnings
    check_temperature(temperature);

    // Display the new temperature
    display_temperature(temperature);

    // Sleep for the specified update interval
    sleep(TEMP_UPDATE_INTERVAL);
  }

  return 0;
}

// Generates a random temperature between TEMP_LOW_LIMIT and TEMP_HIGH_LIMIT
float generate_temperature() {
  return (float)(rand() % (TEMP_HIGH_LIMIT - TEMP_LOW_LIMIT + 1)) + TEMP_LOW_LIMIT;
}

// Displays the given temperature in degrees Fahrenheit
void display_temperature(float temperature) {
  printf("Current temperature: %.1f degrees Fahrenheit\n", temperature);
}

// Checks the given temperature and displays a warning if it is outside the acceptable range
void check_temperature(float temperature) {
  if (temperature < TEMP_LOW_LIMIT) {
    printf("Warning: Temperature is too low!\n");
  } else if (temperature > TEMP_HIGH_LIMIT) {
    printf("Warning: Temperature is too high!\n");
  }
}