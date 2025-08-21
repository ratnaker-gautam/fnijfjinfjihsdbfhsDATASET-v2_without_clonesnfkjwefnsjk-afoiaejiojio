//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the temperature sensor's range
#define MIN_TEMP -50  // Degrees Celcius
#define MAX_TEMP 50   // Degrees Celcius

// Define the alarm threshold
#define ALARM_TEMP 30 // Degrees Celcius

// Define the time interval for temperature readings
#define TIME_INTERVAL 1 // Seconds

// Define the number of temperature readings to store
#define NUM_READINGS 100

// Create an array to store the temperature readings
float temperatures[NUM_READINGS];

// Create a function to generate a random temperature within the specified range
float generate_temperature(void) {
  return (float) (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;
}

// Create a function to monitor the temperature
void monitor_temperature(void) {
  int i;

  // Initialize the temperature readings array
  for (i = 0; i < NUM_READINGS; i++) {
    temperatures[i] = generate_temperature();
  }

  // Continuously monitor the temperature
  while (1) {
    // Generate a new temperature reading
    float new_temperature = generate_temperature();

    // Shift the temperature readings array
    for (i = 0; i < NUM_READINGS - 1; i++) {
      temperatures[i] = temperatures[i + 1];
    }

    // Store the new temperature reading
    temperatures[NUM_READINGS - 1] = new_temperature;

    // Check if the temperature is above the alarm threshold
    if (new_temperature > ALARM_TEMP) {
      // Trigger the alarm
      printf("Alarm! Temperature has exceeded %d degrees Celcius.\n", ALARM_TEMP);
    }

    // Sleep for the specified time interval
    sleep(TIME_INTERVAL);
  }
}

// Main function
int main(void) {
  // Initialize the random number generator
  srand(time(NULL));

  // Monitor the temperature
  monitor_temperature();

  return 0;
}