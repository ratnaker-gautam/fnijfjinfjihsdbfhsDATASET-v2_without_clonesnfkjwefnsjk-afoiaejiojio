//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the temperature sensor values
#define TEMP_SENSOR_1 25.0
#define TEMP_SENSOR_2 27.0
#define TEMP_SENSOR_3 29.0

// Define the temperature thresholds
#define TEMP_THRESHOLD_LOW 20.0
#define TEMP_THRESHOLD_HIGH 30.0

// Define the alert message
#define ALERT_MESSAGE "Warning: Temperature outside of acceptable range!"

// Initialize the temperature monitor
void init_temp_monitor() {
  // Start the temperature sensor
  printf("Starting temperature sensor...\n");
  // Set the temperature thresholds
  printf("Setting temperature thresholds...\n");
}

// Read the temperature from the sensors
double read_temperature(int sensor_num) {
  // Read the temperature from the specified sensor
  printf("Reading temperature from sensor %d...\n", sensor_num);
  switch (sensor_num) {
    case 1:
      return TEMP_SENSOR_1;
    case 2:
      return TEMP_SENSOR_2;
    case 3:
      return TEMP_SENSOR_3;
    default:
      printf("Invalid sensor number!\n");
      return -1.0;
  }
}

// Check the temperature and generate an alert if necessary
void check_temperature() {
  // Read the temperature from all three sensors
  double temp1 = read_temperature(1);
  double temp2 = read_temperature(2);
  double temp3 = read_temperature(3);

  // Check if any of the temperatures are outside of the acceptable range
  if (temp1 < TEMP_THRESHOLD_LOW || temp1 > TEMP_THRESHOLD_HIGH ||
      temp2 < TEMP_THRESHOLD_LOW || temp2 > TEMP_THRESHOLD_HIGH ||
      temp3 < TEMP_THRESHOLD_LOW || temp3 > TEMP_THRESHOLD_HIGH) {
    // Generate an alert
    printf(ALERT_MESSAGE);
  }
}

// Main program loop
int main() {
  // Initialize the temperature monitor
  init_temp_monitor();

  // Run the temperature monitor loop
  while (1) {
    // Check the temperature
    check_temperature();

    // Sleep for 1 second
    sleep(1);
  }

  return 0;
}