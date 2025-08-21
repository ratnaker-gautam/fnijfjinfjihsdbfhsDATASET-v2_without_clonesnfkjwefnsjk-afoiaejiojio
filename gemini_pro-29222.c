//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the temperature range for the post-apocalyptic world
#define MIN_TEMP -50
#define MAX_TEMP 150

// Define the number of temperature readings to take
#define NUM_READINGS 5

// Define the temperature sensor
int temperature_sensor() {
  // Generate a random temperature reading within the specified range
  return rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
}

// Define the main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Take a series of temperature readings
  int readings[NUM_READINGS];
  for (int i = 0; i < NUM_READINGS; i++) {
    readings[i] = temperature_sensor();
  }

  // Display the temperature readings
  printf("Temperature readings:\n");
  for (int i = 0; i < NUM_READINGS; i++) {
    printf("%d degrees Celsius\n", readings[i]);
  }

  // Calculate the average temperature
  int average_temp = 0;
  for (int i = 0; i < NUM_READINGS; i++) {
    average_temp += readings[i];
  }
  average_temp /= NUM_READINGS;

  // Display the average temperature
  printf("Average temperature: %d degrees Celsius\n", average_temp);

  // Determine if the temperature is too hot or too cold
  if (average_temp < MIN_TEMP) {
    printf("Warning: Temperature is too cold!\n");
  } else if (average_temp > MAX_TEMP) {
    printf("Warning: Temperature is too hot!\n");
  } else {
    printf("Temperature is within acceptable range.\n");
  }

  return 0;
}