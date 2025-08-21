//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the temperature sensor readings
#define SENSOR_MIN_TEMP 0
#define SENSOR_MAX_TEMP 100

// Define the temperature alarm thresholds
#define ALARM_LOW_TEMP 20
#define ALARM_HIGH_TEMP 80

// Define the temperature display format
#define TEMP_DISPLAY_FORMAT "%3d"

// Define the temperature alarm message
#define TEMP_ALARM_MESSAGE "TEMPERATURE ALARM: %d°C"

// Get a random temperature reading from the sensor
int get_temperature() {
  // Seed the random number generator with the current time
  srand(time(NULL));

  // Generate a random temperature reading between the minimum and maximum values
  return SENSOR_MIN_TEMP + rand() % (SENSOR_MAX_TEMP - SENSOR_MIN_TEMP + 1);
}

// Check if the temperature is within the normal range
int is_temperature_normal(int temperature) {
  return temperature >= ALARM_LOW_TEMP && temperature <= ALARM_HIGH_TEMP;
}

// Display the temperature reading
void display_temperature(int temperature) {
  printf("Temperature: " TEMP_DISPLAY_FORMAT "°C\n", temperature);
}

// Display the temperature alarm message
void display_temperature_alarm(int temperature) {
  printf(TEMP_ALARM_MESSAGE, temperature);
}

// Monitor the temperature and display the readings and alarms
void monitor_temperature() {
  // Get the initial temperature reading
  int temperature = get_temperature();

  // Display the initial temperature reading
  display_temperature(temperature);

  // Loop forever, getting new temperature readings and displaying the readings and alarms
  while (1) {
    // Get a new temperature reading
    temperature = get_temperature();

    // Display the new temperature reading
    display_temperature(temperature);

    // Check if the temperature is within the normal range
    if (!is_temperature_normal(temperature)) {
      // Display the temperature alarm message
      display_temperature_alarm(temperature);
    }
  }
}

int main() {
  // Monitor the temperature
  monitor_temperature();

  return 0;
}