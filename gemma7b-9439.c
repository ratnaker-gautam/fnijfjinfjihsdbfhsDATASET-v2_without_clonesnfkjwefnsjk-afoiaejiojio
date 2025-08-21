//Gemma-7B DATASET v1.0 Category: Smart home automation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define NUM_SENSORS 4
#define NUM_LIGHTS 2

typedef struct Sensor {
  int sensor_id;
  char state;
  char name[20];
} Sensor;

typedef struct Light {
  int light_id;
  char state;
  char name[20];
} Light;

Sensor sensors[NUM_SENSORS] = {
  {1, 'H', "Front Door"},
  {2, 'L', "Living Room"},
  {3, 'H', "Back Door"},
  {4, 'L', "Kitchen"}
};

Light lights[NUM_LIGHTS] = {
  {1, 'O', "Living Room Light"},
  {2, 'O', "Kitchen Light"}
};

void process_sensors() {
  for (int i = 0; i < NUM_SENSORS; i++) {
    switch (sensors[i].state) {
      case 'H':
        printf("Sensor %d: %s is OPEN\n", sensors[i].sensor_id, sensors[i].name);
        lights[0].state = 'H';
        break;
      case 'L':
        printf("Sensor %d: %s is CLOSED\n", sensors[i].sensor_id, sensors[i].name);
        lights[0].state = 'L';
        break;
    }
  }
}

void process_lights() {
  for (int i = 0; i < NUM_LIGHTS; i++) {
    switch (lights[i].state) {
      case 'O':
        printf("Light %d: %s is OFF\n", lights[i].light_id, lights[i].name);
        break;
      case 'H':
        printf("Light %d: %s is ON\n", lights[i].light_id, lights[i].name);
        break;
    }
  }
}

int main() {
  while (1) {
    process_sensors();
    process_lights();
    sleep(1);
  }
}