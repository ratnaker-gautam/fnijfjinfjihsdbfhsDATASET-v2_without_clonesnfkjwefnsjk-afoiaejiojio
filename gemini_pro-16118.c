//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: future-proof
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 32

typedef struct {
  char name[MAX_NAME_LENGTH];
  float temperature;
  time_t timestamp;
} TemperatureReading;

typedef struct {
  char *name;
  size_t name_length;
  TemperatureReading *readings;
  size_t reading_count;
  size_t reading_capacity;
} TemperatureMonitor;

TemperatureMonitor *create_temperature_monitor(const char *name) {
  TemperatureMonitor *monitor = malloc(sizeof(TemperatureMonitor));
  if (!monitor) {
    return NULL;
  }

  monitor->name = malloc(strlen(name) + 1);
  if (!monitor->name) {
    free(monitor);
    return NULL;
  }

  strcpy(monitor->name, name);
  monitor->name_length = strlen(name);
  monitor->readings = NULL;
  monitor->reading_count = 0;
  monitor->reading_capacity = 0;

  return monitor;
}

void destroy_temperature_monitor(TemperatureMonitor *monitor) {
  if (!monitor) {
    return;
  }

  free(monitor->name);
  for (size_t i = 0; i < monitor->reading_count; i++) {
    free(monitor->readings[i].name);
  }
  free(monitor->readings);
  free(monitor);
}

bool add_temperature_reading(TemperatureMonitor *monitor, const char *name, float temperature) {
  if (!monitor || !name) {
    return false;
  }

  if (monitor->reading_count == monitor->reading_capacity) {
    size_t new_capacity = monitor->reading_capacity * 2;
    if (!new_capacity) {
      return false;
    }

    TemperatureReading *new_readings = realloc(monitor->readings, new_capacity * sizeof(TemperatureReading));
    if (!new_readings) {
      return false;
    }

    monitor->readings = new_readings;
    monitor->reading_capacity = new_capacity;
  }

  size_t name_length = strlen(name);
  char *name_copy = malloc(name_length + 1);
  if (!name_copy) {
    return false;
  }

  strcpy(name_copy, name);

  TemperatureReading reading = {
    .name = name_copy,
    .temperature = temperature,
    .timestamp = time(NULL),
  };

  monitor->readings[monitor->reading_count] = reading;
  monitor->reading_count++;

  return true;
}

void print_temperature_monitor(const TemperatureMonitor *monitor) {
  if (!monitor) {
    return;
  }

  printf("Temperature Monitor: %s\n", monitor->name);
  for (size_t i = 0; i < monitor->reading_count; i++) {
    const TemperatureReading *reading = &monitor->readings[i];
    printf("  * %s: %.2f °C (%s)\n", reading->name, reading->temperature, ctime(&reading->timestamp));
  }
}

int main() {
  TemperatureMonitor *monitor = create_temperature_monitor("My Temperature Monitor");
  if (!monitor) {
    return EXIT_FAILURE;
  }

  add_temperature_reading(monitor, "Kitchen", 22.5);
  add_temperature_reading(monitor, "Living Room", 20.3);
  add_temperature_reading(monitor, "Bedroom", 18.7);

  print_temperature_monitor(monitor);

  destroy_temperature_monitor(monitor);

  return EXIT_SUCCESS;
}