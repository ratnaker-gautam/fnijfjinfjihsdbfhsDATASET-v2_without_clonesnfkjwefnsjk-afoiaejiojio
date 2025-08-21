//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the minimum and maximum temperature values
#define MIN_TEMP 0
#define MAX_TEMP 100

// Define the number of temperature readings to take
#define NUM_READINGS 10

// Define the time interval between readings (in seconds)
#define TIME_INTERVAL 1

// Get the current temperature
int get_temperature() {
  // Get the current time
  time_t t = time(NULL);

  // Calculate the random temperature
  int temp = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;

  // Return the temperature
  return temp;
}

// Print the temperature readings
void print_readings(int readings[]) {
  // Print the header
  printf("Temperature Readings:\n");

  // Print each reading
  for (int i = 0; i < NUM_READINGS; i++) {
    printf("%d\n", readings[i]);
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Declare an array to store the temperature readings
  int readings[NUM_READINGS];

  // Get the temperature readings
  for (int i = 0; i < NUM_READINGS; i++) {
    readings[i] = get_temperature();
    sleep(TIME_INTERVAL);
  }

  // Print the temperature readings
  print_readings(readings);

  return 0;
}