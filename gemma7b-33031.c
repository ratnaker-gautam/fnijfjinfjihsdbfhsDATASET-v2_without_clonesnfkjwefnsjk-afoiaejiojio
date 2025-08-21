//Gemma-7B DATASET v1.0 Category: Intrusion detection system ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/sysctl.h>
#include <netdb.h>

#define MAX_PACKET_SIZE 1024

struct intrusion_detection_system {
  int sensor_id;
  char sensor_name[256];
  int sensor_status;
  struct intrusion_detection_system* next;
};

struct intrusion_detection_system* head = NULL;

void insert_sensor(int sensor_id, char* sensor_name, int sensor_status) {
  struct intrusion_detection_system* new_sensor = malloc(sizeof(struct intrusion_detection_system));
  new_sensor->sensor_id = sensor_id;
  strcpy(new_sensor->sensor_name, sensor_name);
  new_sensor->sensor_status = sensor_status;
  new_sensor->next = NULL;

  if (head == NULL) {
    head = new_sensor;
  } else {
    struct intrusion_detection_system* current = head;
    while (current->next) {
      current = current->next;
    }
    current->next = new_sensor;
  }
}

int main() {
  insert_sensor(1, "Kitchen Door", 0);
  insert_sensor(2, "Living Room Door", 1);
  insert_sensor(3, "Master Bedroom Door", 0);

  struct intrusion_detection_system* current = head;
  while (current) {
    printf("Sensor ID: %d, Sensor Name: %s, Sensor Status: %d\n", current->sensor_id, current->sensor_name, current->sensor_status);
    current = current->next;
  }

  return 0;
}