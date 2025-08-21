//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the minimum and maximum temperatures
#define MIN_TEMP 0
#define MAX_TEMP 100

// Define the number of temperature readings to take
#define NUM_READINGS 10

// Define the delay between readings (in seconds)
#define DELAY 1

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the temperature readings array
  int temperatures[NUM_READINGS];

  // Generate the temperature readings
  for (int i = 0; i < NUM_READINGS; i++) {
    temperatures[i] = (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;
  }

  // Print the temperature readings
  printf("Temperature readings:\n");
  for (int i = 0; i < NUM_READINGS; i++) {
    printf("%d\n", temperatures[i]);
  }

  // Calculate the average temperature
  int average_temp = 0;
  for (int i = 0; i < NUM_READINGS; i++) {
    average_temp += temperatures[i];
  }
  average_temp /= NUM_READINGS;

  // Print the average temperature
  printf("Average temperature: %d\n", average_temp);

  // Determine if the temperature is too high or too low
  if (average_temp < MIN_TEMP) {
    printf("The temperature is too low!\n");
  } else if (average_temp > MAX_TEMP) {
    printf("The temperature is too high!\n");
  } else {
    printf("The temperature is within the acceptable range.\n");
  }

  return 0;
}