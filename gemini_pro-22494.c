//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
#include <time.h>
#include <assert.h>

#define MAX_READINGS 1000

int main() {
  int readings[MAX_READINGS];
  int i, j, k, n;
  double temp, avg, stddev;
  char *unit = "°C";

  // Generate some random temperature readings
  srand(time(NULL));
  for (i = 0; i < MAX_READINGS; i++) {
    readings[i] = rand() % 100;
  }

  // Calculate the average temperature
  avg = 0;
  for (i = 0; i < MAX_READINGS; i++) {
    avg += readings[i];
  }
  avg /= MAX_READINGS;

  // Calculate the standard deviation
  stddev = 0;
  for (i = 0; i < MAX_READINGS; i++) {
    stddev += pow(readings[i] - avg, 2);
  }
  stddev /= MAX_READINGS;
  stddev = sqrt(stddev);

  // Print the results
  printf("Temperature Monitor\n");
  printf("------------------\n");
  printf("Average temperature: %.2f %s\n", avg, unit);
  printf("Standard deviation: %.2f %s\n", stddev, unit);
  printf("\n");

  // Plot the temperature readings
  for (i = 0; i < MAX_READINGS; i++) {
    printf("%d ", readings[i]);
  }
  printf("\n");

  return 0;
}