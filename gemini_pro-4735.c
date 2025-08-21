//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the temperature sensor readings
#define MIN_TEMP 0
#define MAX_TEMP 100

// Define the temperature alarm thresholds
#define LOW_TEMP_ALARM 10
#define HIGH_TEMP_ALARM 90

// Define the temperature monitoring interval (in seconds)
#define MONITORING_INTERVAL 5

// Define the number of temperature readings to store in the buffer
#define BUFFER_SIZE 10

// Create a buffer to store the temperature readings
int temperature_buffer[BUFFER_SIZE];

// Create a variable to store the current temperature reading
int current_temperature;

// Create a variable to store the average temperature over the last BUFFER_SIZE readings
int average_temperature;

// Create a variable to store the maximum temperature over the last BUFFER_SIZE readings
int max_temperature;

// Create a variable to store the minimum temperature over the last BUFFER_SIZE readings
int min_temperature;

// Create a variable to store the number of temperature readings that have been taken
int num_readings;

// Create a variable to store the time of the last temperature reading
time_t last_reading_time;

// Initialize the temperature monitoring system
void init_temperature_monitor() {
  // Initialize the temperature buffer
  for (int i = 0; i < BUFFER_SIZE; i++) {
    temperature_buffer[i] = 0;
  }

  // Initialize the current temperature reading
  current_temperature = 0;

  // Initialize the average temperature
  average_temperature = 0;

  // Initialize the maximum temperature
  max_temperature = 0;

  // Initialize the minimum temperature
  min_temperature = 100;

  // Initialize the number of temperature readings
  num_readings = 0;

  // Initialize the time of the last temperature reading
  last_reading_time = time(NULL);
}

// Get the current temperature reading from the sensor
int get_current_temperature() {
  // Simulate getting the temperature reading from the sensor
  return rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
}

// Update the temperature monitoring system with the current temperature reading
void update_temperature_monitor(int temperature) {
  // Add the current temperature reading to the buffer
  temperature_buffer[num_readings % BUFFER_SIZE] = temperature;

  // Increment the number of temperature readings
  num_readings++;

  // Update the current temperature reading
  current_temperature = temperature;

  // Update the average temperature
  average_temperature = 0;
  for (int i = 0; i < BUFFER_SIZE; i++) {
    average_temperature += temperature_buffer[i];
  }
  average_temperature /= num_readings;

  // Update the maximum temperature
  max_temperature = 0;
  for (int i = 0; i < BUFFER_SIZE; i++) {
    if (temperature_buffer[i] > max_temperature) {
      max_temperature = temperature_buffer[i];
    }
  }

  // Update the minimum temperature
  min_temperature = 100;
  for (int i = 0; i < BUFFER_SIZE; i++) {
    if (temperature_buffer[i] < min_temperature) {
      min_temperature = temperature_buffer[i];
    }
  }

  // Update the time of the last temperature reading
  last_reading_time = time(NULL);
}

// Check if the temperature is within the normal range
int is_temperature_normal(int temperature) {
  return temperature >= LOW_TEMP_ALARM && temperature <= HIGH_TEMP_ALARM;
}

// Print the temperature monitoring system status
void print_temperature_monitor_status() {
  printf("Current temperature: %d\n", current_temperature);
  printf("Average temperature: %d\n", average_temperature);
  printf("Maximum temperature: %d\n", max_temperature);
  printf("Minimum temperature: %d\n", min_temperature);
  printf("Number of temperature readings: %d\n", num_readings);
  printf("Time of last temperature reading: %s\n", ctime(&last_reading_time));

  if (is_temperature_normal(current_temperature)) {
    printf("Temperature is normal.\n");
  } else {
    printf("Temperature is abnormal. Please check the system.\n");
  }
}

// Main function
int main() {
  // Initialize the temperature monitoring system
  init_temperature_monitor();

  // Continuously monitor the temperature
  while (1) {
    // Get the current temperature reading from the sensor
    int temperature = get_current_temperature();

    // Update the temperature monitoring system with the current temperature reading
    update_temperature_monitor(temperature);

    // Print the temperature monitoring system status
    print_temperature_monitor_status();

    // Sleep for the monitoring interval
    sleep(MONITORING_INTERVAL);
  }

  return 0;
}