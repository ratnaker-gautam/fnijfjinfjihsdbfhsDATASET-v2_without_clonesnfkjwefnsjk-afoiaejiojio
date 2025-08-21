//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

// Define the temperature range
#define MIN_TEMP 0
#define MAX_TEMP 100

// Define the alarm threshold
#define ALARM_THRESHOLD 90

// Define the sampling interval
#define SAMPLING_INTERVAL 1

// Create a random temperature generator
int get_random_temperature() {
  return (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;
}

// Create a temperature monitor
void temperature_monitor() {
  // Initialize the temperature
  int temperature = get_random_temperature();

  // Run the monitor loop
  while (1) {
    // Get the current temperature
    temperature = get_random_temperature();

    // Check if the temperature is above the alarm threshold
    if (temperature > ALARM_THRESHOLD) {
      // Trigger the alarm
      printf("ALARM! Temperature has exceeded %d degrees Celsius.\n", ALARM_THRESHOLD);
    }

    // Print the current temperature
    printf("Current temperature: %d degrees Celsius.\n", temperature);

    // Sleep for the sampling interval
    sleep(SAMPLING_INTERVAL);
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Start the temperature monitor
  temperature_monitor();

  return 0;
}