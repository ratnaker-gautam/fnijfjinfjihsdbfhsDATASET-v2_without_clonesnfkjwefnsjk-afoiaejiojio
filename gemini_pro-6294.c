//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define temperature sensor data structure
typedef struct {
  float temperature;
  time_t timestamp;
} TemperatureData;

// Define temperature monitor data structure
typedef struct {
  float min_temperature;
  float max_temperature;
  float avg_temperature;
} TemperatureMonitor;

// Initialize temperature sensor
TemperatureData init_temperature_sensor() {
  // Simulate random temperature reading
  float temperature = (float)(rand() % 100) / 10;

  // Get current timestamp
  time_t timestamp = time(NULL);

  // Return temperature sensor data
  return (TemperatureData){.temperature = temperature, .timestamp = timestamp};
}

// Update temperature monitor
void update_temperature_monitor(TemperatureMonitor *monitor, TemperatureData data) {
  // Update minimum temperature
  if (data.temperature < monitor->min_temperature) {
    monitor->min_temperature = data.temperature;
  }

  // Update maximum temperature
  if (data.temperature > monitor->max_temperature) {
    monitor->max_temperature = data.temperature;
  }

  // Update average temperature
  monitor->avg_temperature = (monitor->avg_temperature + data.temperature) / 2;
}

// Print temperature monitor data
void print_temperature_monitor(TemperatureMonitor monitor) {
  printf("Temperature Monitor Data:\n");
  printf("  Minimum Temperature: %.1f°C\n", monitor.min_temperature);
  printf("  Maximum Temperature: %.1f°C\n", monitor.max_temperature);
  printf("  Average Temperature: %.1f°C\n", monitor.avg_temperature);
}

int main() {
  // Initialize random number generator
  srand(time(NULL));

  // Initialize temperature monitor
  TemperatureMonitor monitor = {
    .min_temperature = 100,
    .max_temperature = -100,
    .avg_temperature = 0
  };

  // Continuously monitor temperature
  while (1) {
    // Get temperature sensor data
    TemperatureData data = init_temperature_sensor();

    // Update temperature monitor
    update_temperature_monitor(&monitor, data);

    // Print temperature monitor data
    print_temperature_monitor(monitor);

    // Sleep for 1 second
    sleep(1);
  }

  return 0;
}