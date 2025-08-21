//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: Linus Torvalds
// Linus Torvalds-style C Temperature Monitor

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define temperature sensor reading function
int read_temperature() {
  // Imagine this function reads the temperature from a real sensor
  return rand() % 100;  // Return a random temperature in Celsius
}

int main() {
  // Welcome message
  printf("Welcome to the Linus Torvalds-style Temperature Monitor!\n");
  printf("Press any key to start monitoring...\n");
  getchar();

  // Initialize variables
  int temperature = 0;
  int max_temperature = 0;
  int min_temperature = 100;
  int num_readings = 0;

  // Start monitoring loop
  while (1) {
    // Read temperature
    temperature = read_temperature();

    // Update statistics
    num_readings++;
    if (temperature > max_temperature) {
      max_temperature = temperature;
    }
    if (temperature < min_temperature) {
      min_temperature = temperature;
    }

    // Display current and statistics
    printf("Current Temperature: %d°C\n", temperature);
    printf("Max Temperature: %d°C\n", max_temperature);
    printf("Min Temperature: %d°C\n", min_temperature);
    printf("Number of Readings: %d\n", num_readings);

    // Wait for a bit before next reading
    sleep(1);
  }

  // Farewell message (this should never be reached)
  printf("Temperature monitoring stopped.\n");
  return 0;
}