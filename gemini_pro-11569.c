//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the temperature sensor readings
#define TEMP_SENSOR_1 25
#define TEMP_SENSOR_2 27
#define TEMP_SENSOR_3 29

// Define the alarm thresholds
#define TEMP_ALARM_LOW 20
#define TEMP_ALARM_HIGH 30

// Define the number of temperature sensors
#define NUM_TEMP_SENSORS 3

// Declare the temperature sensor values
int temp_sensors[NUM_TEMP_SENSORS] = {TEMP_SENSOR_1, TEMP_SENSOR_2, TEMP_SENSOR_3};

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Continuously monitor the temperature sensors
  while (1) {
    // Get the current time
    time_t current_time = time(NULL);

    // Print the current time
    printf("Current time: %s", ctime(&current_time));

    // Print the temperature sensor readings
    printf("Temperature sensor readings:\n");
    for (int i = 0; i < NUM_TEMP_SENSORS; i++) {
      printf("Sensor %d: %d degrees Celsius\n", i + 1, temp_sensors[i]);
    }

    // Check if any of the temperature sensors have exceeded the alarm thresholds
    int alarm_triggered = 0;
    for (int i = 0; i < NUM_TEMP_SENSORS; i++) {
      if (temp_sensors[i] < TEMP_ALARM_LOW || temp_sensors[i] > TEMP_ALARM_HIGH) {
        alarm_triggered = 1;
        break;
      }
    }

    // If an alarm has been triggered, print an alert message
    if (alarm_triggered) {
      printf("!!! TEMPERATURE ALARM TRIGGERED !!!\n");
    }

    // Sleep for 1 second
    sleep(1);

    // Update the temperature sensor readings
    for (int i = 0; i < NUM_TEMP_SENSORS; i++) {
      temp_sensors[i] += (rand() % 3) - 1;
    }
  }

  return 0;
}