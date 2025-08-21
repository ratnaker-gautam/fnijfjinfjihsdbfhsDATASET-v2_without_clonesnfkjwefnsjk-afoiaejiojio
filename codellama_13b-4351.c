//Code Llama-13B DATASET v1.0 Category: Smart home automation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>

#define NUM_SENSORS 5
#define SENSOR_POLL_INTERVAL 5 // seconds

// Sensor values
int sensor_values[NUM_SENSORS] = {0};

// Sensor names
char *sensor_names[NUM_SENSORS] = {
  "Light sensor",
  "Motion sensor",
  "Temperature sensor",
  "Humidity sensor",
  "Gas sensor"
};

// Sensor thresholds
int sensor_thresholds[NUM_SENSORS] = {
  200,
  10,
  25,
  50,
  1000
};

// Sensor states
int sensor_states[NUM_SENSORS] = {
  0,
  0,
  0,
  0,
  0
};

// Function to read sensor values
void read_sensors() {
  for (int i = 0; i < NUM_SENSORS; i++) {
    sensor_values[i] = rand() % 1000;
  }
}

// Function to check sensor thresholds
void check_thresholds() {
  for (int i = 0; i < NUM_SENSORS; i++) {
    if (sensor_values[i] > sensor_thresholds[i]) {
      sensor_states[i] = 1;
    } else {
      sensor_states[i] = 0;
    }
  }
}

// Function to print sensor values and states
void print_sensors() {
  for (int i = 0; i < NUM_SENSORS; i++) {
    printf("%s: %d (%s)\n", sensor_names[i], sensor_values[i], sensor_states[i] ? "ALARM" : "OK");
  }
}

// Main function
int main() {
  srand(time(NULL));

  while (1) {
    read_sensors();
    check_thresholds();
    print_sensors();
    sleep(SENSOR_POLL_INTERVAL);
  }

  return 0;
}