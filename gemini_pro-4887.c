//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the temperature sensor's resolution
#define TEMP_SENSOR_RESOLUTION 0.1

// Define the temperature sensor's maximum and minimum values
#define TEMP_SENSOR_MAX 100.0
#define TEMP_SENSOR_MIN 0.0

// Define the temperature monitor's sampling period
#define TEMP_MONITOR_SAMPLING_PERIOD 1.0

// Initialize the temperature sensor
double temperature_sensor_init() {
  // Simulate the temperature sensor by generating a random value between TEMP_SENSOR_MIN and TEMP_SENSOR_MAX
  return TEMP_SENSOR_MIN + (double)rand() / (RAND_MAX / (TEMP_SENSOR_MAX - TEMP_SENSOR_MIN));
}

// Read the temperature from the sensor
double temperature_sensor_read() {
  // Simulate the temperature sensor by generating a random value between TEMP_SENSOR_MIN and TEMP_SENSOR_MAX
  return TEMP_SENSOR_MIN + (double)rand() / (RAND_MAX / (TEMP_SENSOR_MAX - TEMP_SENSOR_MIN));
}

// Initialize the temperature monitor
void temperature_monitor_init() {
  // Initialize the temperature sensor
  temperature_sensor_init();
}

// Sample the temperature from the sensor
double temperature_monitor_sample() {
  // Read the temperature from the sensor
  double temperature = temperature_sensor_read();

  // Round the temperature to the nearest TEMP_SENSOR_RESOLUTION
  temperature = round(temperature / TEMP_SENSOR_RESOLUTION) * TEMP_SENSOR_RESOLUTION;

  // Return the temperature
  return temperature;
}

// Display the temperature
void temperature_monitor_display(double temperature) {
  // Print the temperature to the console
  printf("Temperature: %.1f degrees Celsius\n", temperature);
}

// Main function
int main() {
  // Initialize the temperature monitor
  temperature_monitor_init();

  // Sample the temperature from the sensor
  double temperature = temperature_monitor_sample();

  // Display the temperature
  temperature_monitor_display(temperature);

  // Return 0 to indicate successful execution
  return 0;
}