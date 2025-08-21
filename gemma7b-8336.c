//Gemma-7B DATASET v1.0 Category: Intrusion detection system ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENSOR_NUM 10

typedef struct Sensor {
  int sensor_id;
  char status;
  char last_status;
  int time_since_last_status_change;
} Sensor;

Sensor sensors[MAX_SENSOR_NUM];

void init_sensors() {
  for (int i = 0; i < MAX_SENSOR_NUM; i++) {
    sensors[i].sensor_id = i;
    sensors[i].status = 'N';
    sensors[i].last_status = 'N';
    sensors[i].time_since_last_status_change = 0;
  }
}

void update_sensor_status(int sensor_id, char status) {
  sensors[sensor_id].last_status = sensors[sensor_id].status;
  sensors[sensor_id].status = status;
  sensors[sensor_id].time_since_last_status_change = 0;
}

void check_intrusion() {
  for (int i = 0; i < MAX_SENSOR_NUM; i++) {
    if (sensors[i].status != sensors[i].last_status && sensors[i].status == 'A') {
      printf("Intrusion detected at sensor %d!\n", sensors[i].sensor_id);
    }
  }
}

int main() {
  init_sensors();

  // Simulate sensor updates
  update_sensor_status(2, 'A');
  update_sensor_status(5, 'A');

  // Check for intrusion
  check_intrusion();

  return 0;
}