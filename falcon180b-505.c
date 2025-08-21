//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENSORS 10
#define MAX_ACTUATORS 10

typedef struct {
  char name[50];
  int value;
} sensor_t;

typedef struct {
  char name[50];
  int value;
} actuator_t;

sensor_t sensors[MAX_SENSORS];
actuator_t actuators[MAX_ACTUATORS];

int num_sensors = 0;
int num_actuators = 0;

void add_sensor(char* name, int value) {
  if (num_sensors >= MAX_SENSORS) {
    printf("Error: Maximum number of sensors reached.\n");
    return;
  }
  strcpy(sensors[num_sensors].name, name);
  sensors[num_sensors].value = value;
  num_sensors++;
}

void add_actuator(char* name, int value) {
  if (num_actuators >= MAX_ACTUATORS) {
    printf("Error: Maximum number of actuators reached.\n");
    return;
  }
  strcpy(actuators[num_actuators].name, name);
  actuators[num_actuators].value = value;
  num_actuators++;
}

void set_sensor_value(int index, int value) {
  if (index >= 0 && index < num_sensors) {
    sensors[index].value = value;
  } else {
    printf("Error: Invalid sensor index.\n");
  }
}

void set_actuator_value(int index, int value) {
  if (index >= 0 && index < num_actuators) {
    actuators[index].value = value;
  } else {
    printf("Error: Invalid actuator index.\n");
  }
}

void print_sensor_values() {
  printf("Sensor values:\n");
  for (int i = 0; i < num_sensors; i++) {
    printf("%s: %d\n", sensors[i].name, sensors[i].value);
  }
}

void print_actuator_values() {
  printf("Actuator values:\n");
  for (int i = 0; i < num_actuators; i++) {
    printf("%s: %d\n", actuators[i].name, actuators[i].value);
  }
}

int main() {
  add_sensor("Temperature", 20);
  add_sensor("Humidity", 60);
  add_actuator("Fan", 0);
  add_actuator("Air Conditioner", 0);

  set_sensor_value(0, 22);
  set_actuator_value(0, 1);

  print_sensor_values();
  print_actuator_values();

  return 0;
}