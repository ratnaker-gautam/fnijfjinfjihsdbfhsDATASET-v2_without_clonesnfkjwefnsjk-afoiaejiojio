//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SENSORS 10

// Define the sensor data structure
typedef struct {
  char name[32];
  float temperature;
  time_t last_updated;
} sensor_data;

// Function to read the temperature from a sensor
float read_temperature(char *name) {
  // Simulate reading the temperature from a sensor
  return rand() % 100 / 10.0;
}

// Function to update the sensor data
void update_sensor_data(sensor_data *sensors, int num_sensors) {
  for (int i = 0; i < num_sensors; i++) {
    sensors[i].temperature = read_temperature(sensors[i].name);
    sensors[i].last_updated = time(NULL);
  }
}

// Function to print the sensor data
void print_sensor_data(sensor_data *sensors, int num_sensors) {
  printf("Sensor Data:\n");
  for (int i = 0; i < num_sensors; i++) {
    printf("%s: %.1f degrees Celsius (last updated: %s)\n",
           sensors[i].name, sensors[i].temperature, ctime(&sensors[i].last_updated));
  }
}

// Main function
int main() {
  // Create an array of sensor data structures
  sensor_data sensors[MAX_SENSORS];

  // Initialize the sensor data
  for (int i = 0; i < MAX_SENSORS; i++) {
    sprintf(sensors[i].name, "Sensor %d", i + 1);
    sensors[i].temperature = 0.0;
    sensors[i].last_updated = 0;
  }

  // Continuously update and print the sensor data
  while (1) {
    update_sensor_data(sensors, MAX_SENSORS);
    print_sensor_data(sensors, MAX_SENSORS);

    // Sleep for 1 second
    sleep(1);
  }

  return 0;
}