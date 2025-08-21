//Gemma-7B DATASET v1.0 Category: Intrusion detection system ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

#define MAX_SENSOR_NUM 10

typedef struct Sensor {
  int sensor_num;
  int status;
  char type;
} Sensor;

Sensor sensors[MAX_SENSOR_NUM];

void initializeSensors() {
  for (int i = 0; i < MAX_SENSOR_NUM; i++) {
    sensors[i].sensor_num = i + 1;
    sensors[i].status = 0;
    sensors[i].type = 'A';
  }
}

void checkSensors() {
  for (int i = 0; i < MAX_SENSOR_NUM; i++) {
    if (sensors[i].status == 1) {
      switch (sensors[i].type) {
        case 'A':
          printf("Sensor %d: Alarm!\n", sensors[i].sensor_num);
          break;
        case 'T':
          printf("Sensor %d: Threat!\n", sensors[i].sensor_num);
          break;
        case 'H':
          printf("Sensor %d: Hijack!\n", sensors[i].sensor_num);
          break;
      }
    }
  }
}

int main() {
  initializeSensors();

  // Simulate sensor activation
  sensors[5].status = 1;
  sensors[2].status = 1;

  checkSensors();

  return 0;
}