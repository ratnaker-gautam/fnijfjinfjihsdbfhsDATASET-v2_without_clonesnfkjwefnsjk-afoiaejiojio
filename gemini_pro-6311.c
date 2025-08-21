//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Declare the main function
int main(void) {

  // Initialize the random number generator
  srand(time(NULL));

  // Create an array of temperature readings
  float temperatures[100];

  // Populate the array with random temperature readings
  for (int i = 0; i < 100; i++) {
    temperatures[i] = (float) (rand() % 100) / 10.0;
  }

  // Print the temperature readings
  printf("Temperature readings:\n");
  for (int i = 0; i < 100; i++) {
    printf("%f\n", temperatures[i]);
  }

  // Calculate the average temperature
  float average_temperature = 0.0;
  for (int i = 0; i < 100; i++) {
    average_temperature += temperatures[i];
  }
  average_temperature /= 100.0;

  // Print the average temperature
  printf("Average temperature: %f\n", average_temperature);

  // Find the maximum temperature
  float max_temperature = temperatures[0];
  for (int i = 1; i < 100; i++) {
    if (temperatures[i] > max_temperature) {
      max_temperature = temperatures[i];
    }
  }

  // Print the maximum temperature
  printf("Maximum temperature: %f\n", max_temperature);

  // Find the minimum temperature
  float min_temperature = temperatures[0];
  for (int i = 1; i < 100; i++) {
    if (temperatures[i] < min_temperature) {
      min_temperature = temperatures[i];
    }
  }

  // Print the minimum temperature
  printf("Minimum temperature: %f\n", min_temperature);

  return 0;
}