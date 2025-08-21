//Gemma-7B DATASET v1.0 Category: Intrusion detection system ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_SENSOR_NUM 10

typedef struct Sensor {
  int sensor_num;
  char status;
  char data[1024];
} Sensor;

Sensor sensors[MAX_SENSOR_NUM];

void initialize_sensors() {
  for (int i = 0; i < MAX_SENSOR_NUM; i++) {
    sensors[i].sensor_num = i + 1;
    sensors[i].status = 'N';
  }
}

void read_sensor_data() {
  for (int i = 0; i < MAX_SENSOR_NUM; i++) {
    sensors[i].data[0] = '\0';
    read(sensors[i].sensor_num, sensors[i].data, 1024);
  }
}

void analyze_sensor_data() {
  for (int i = 0; i < MAX_SENSOR_NUM; i++) {
    if (strcmp(sensors[i].data, "Alert!") == 0) {
      sensors[i].status = 'A';
    } else if (strcmp(sensors[i].data, "Warning!") == 0) {
      sensors[i].status = 'W';
    } else {
      sensors[i].status = 'N';
    }
  }
}

void send_alarm(int sensor_num) {
  printf("Sensor %d triggered alarm!\n", sensor_num);
  system("mail -s 'Intrusion Alert' user@example.com < /dev/null");
}

int main() {
  initialize_sensors();
  read_sensor_data();
  analyze_sensor_data();
  for (int i = 0; i < MAX_SENSOR_NUM; i++) {
    if (sensors[i].status == 'A') {
      send_alarm(sensors[i].sensor_num);
    }
  }

  return 0;
}