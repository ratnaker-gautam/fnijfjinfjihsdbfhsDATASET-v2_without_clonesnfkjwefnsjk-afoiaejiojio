//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create an array of temperatures
  int temperatures[100];

  // Generate random temperatures
  for (int i = 0; i < 100; i++) {
    temperatures[i] = rand() % 100;
  }

  // Print the temperatures
  printf("Temperatures:\n");
  for (int i = 0; i < 100; i++) {
    printf("%d ", temperatures[i]);
  }
  printf("\n");

  // Find the minimum temperature
  int min_temp = temperatures[0];
  for (int i = 1; i < 100; i++) {
    if (temperatures[i] < min_temp) {
      min_temp = temperatures[i];
    }
  }

  // Find the maximum temperature
  int max_temp = temperatures[0];
  for (int i = 1; i < 100; i++) {
    if (temperatures[i] > max_temp) {
      max_temp = temperatures[i];
    }
  }

  // Find the average temperature
  int avg_temp = 0;
  for (int i = 0; i < 100; i++) {
    avg_temp += temperatures[i];
  }
  avg_temp /= 100;

  // Print the minimum, maximum, and average temperatures
  printf("Minimum temperature: %d\n", min_temp);
  printf("Maximum temperature: %d\n", max_temp);
  printf("Average temperature: %d\n", avg_temp);

  return 0;
}