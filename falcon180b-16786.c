//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_TEMPERATURES 5
#define TEMPERATURE_LOW 20
#define TEMPERATURE_HIGH 30

int main() {
  int i, j;
  double temperatures[NUM_TEMPERATURES];
  char temperature_strings[NUM_TEMPERATURES][20];
  time_t current_time;
  struct tm *current_tm;

  // Initialize temperatures array
  for (i = 0; i < NUM_TEMPERATURES; i++) {
    temperatures[i] = rand() % (TEMPERATURE_HIGH - TEMPERATURE_LOW + 1) + TEMPERATURE_LOW;
  }

  // Convert temperatures to strings
  for (i = 0; i < NUM_TEMPERATURES; i++) {
    sprintf(temperature_strings[i], "%.2f", temperatures[i]);
  }

  // Get current time
  current_time = time(NULL);
  current_tm = localtime(&current_time);

  // Print header
  printf("\n");
  printf("Current Date and Time: %s\n", asctime(current_tm));
  printf("Temperature Monitor\n");
  printf("--------------------\n");

  // Print temperatures
  for (i = 0; i < NUM_TEMPERATURES; i++) {
    printf("Temperature %d: %s\n", i+1, temperature_strings[i]);
  }

  // Print footer
  printf("\n");
  printf("--------------------\n");
  printf("Press any key to exit...\n");

  // Wait for user input
  getchar();

  return 0;
}