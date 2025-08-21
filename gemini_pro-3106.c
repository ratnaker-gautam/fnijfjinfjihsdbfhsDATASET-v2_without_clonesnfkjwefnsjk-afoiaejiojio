//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the temperature sensor properties
#define SENSOR_MIN_TEMP -40
#define SENSOR_MAX_TEMP 85
#define SENSOR_RESOLUTION 0.1

// Define the alarm threshold
#define ALARM_THRESHOLD 30

// Define the time interval between readings
#define READING_INTERVAL 10

// Define the maximum number of readings to store
#define MAX_READINGS 100

// Create an array to store the temperature readings
float readings[MAX_READINGS];

// Create a variable to store the current reading index
int reading_index = 0;

// Create a variable to store the current temperature
float current_temp;

// Create a variable to store the alarm state
int alarm_state = 0;

// Get a random temperature reading
float get_temperature() {
  // Generate a random number between the minimum and maximum temperature
  float temp = (float)rand() / (float)RAND_MAX * (SENSOR_MAX_TEMP - SENSOR_MIN_TEMP) + SENSOR_MIN_TEMP;

  // Round the temperature to the nearest resolution
  temp = roundf(temp / SENSOR_RESOLUTION) * SENSOR_RESOLUTION;

  return temp;
}

// Update the temperature readings array
void update_readings(float temp) {
  // Add the new reading to the array
  readings[reading_index] = temp;

  // Increment the reading index
  reading_index++;

  // Wrap the reading index around if it reaches the end of the array
  if (reading_index >= MAX_READINGS) {
    reading_index = 0;
  }
}

// Check the alarm state
void check_alarm() {
  // Check if the current temperature is above the alarm threshold
  if (current_temp > ALARM_THRESHOLD) {
    // Set the alarm state to 1
    alarm_state = 1;
  } else {
    // Set the alarm state to 0
    alarm_state = 0;
  }
}

// Print the temperature readings and alarm state
void print_status() {
  // Print the temperature readings
  printf("Temperature readings:\n");
  for (int i = 0; i < reading_index; i++) {
    printf("  %f\n", readings[i]);
  }

  // Print the alarm state
  printf("Alarm state: %d\n", alarm_state);
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Get the initial temperature reading
  current_temp = get_temperature();

  // Update the temperature readings array
  update_readings(current_temp);

  // Check the alarm state
  check_alarm();

  // Print the initial status
  print_status();

  // Loop forever, taking temperature readings and updating the alarm state
  while (1) {
    // Sleep for the specified interval
    sleep(READING_INTERVAL);

    // Get the next temperature reading
    current_temp = get_temperature();

    // Update the temperature readings array
    update_readings(current_temp);

    // Check the alarm state
    check_alarm();

    // Print the status
    print_status();
  }

  return 0;
}