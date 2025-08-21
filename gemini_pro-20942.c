//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define MAX_DEVICES 10

typedef struct {
  char name[32];
  int type; // 0: light, 1: outlet, 2: thermostat
  int state; // 0: off, 1: on, 2: standby
  int level; // 0-100% for lights, 0-100% for outlets, 0-100F for thermostats
} device;

device devices[MAX_DEVICES];
int num_devices = 0;

void add_device(char *name, int type, int state, int level) {
  strcpy(devices[num_devices].name, name);
  devices[num_devices].type = type;
  devices[num_devices].state = state;
  devices[num_devices].level = level;
  num_devices++;
}

void print_devices() {
  for (int i = 0; i < num_devices; i++) {
    printf("%s: ", devices[i].name);
    switch (devices[i].type) {
      case 0:
        printf("light");
        break;
      case 1:
        printf("outlet");
        break;
      case 2:
        printf("thermostat");
        break;
    }
    printf(", ");
    switch (devices[i].state) {
      case 0:
        printf("off");
        break;
      case 1:
        printf("on");
        break;
      case 2:
        printf("standby");
        break;
    }
    printf(", %d%%\n", devices[i].level);
  }
}

void turn_on(char *name) {
  for (int i = 0; i < num_devices; i++) {
    if (strcmp(devices[i].name, name) == 0) {
      devices[i].state = 1;
      break;
    }
  }
}

void turn_off(char *name) {
  for (int i = 0; i < num_devices; i++) {
    if (strcmp(devices[i].name, name) == 0) {
      devices[i].state = 0;
      break;
    }
  }
}

void set_level(char *name, int level) {
  for (int i = 0; i < num_devices; i++) {
    if (strcmp(devices[i].name, name) == 0) {
      devices[i].level = level;
      break;
    }
  }
}

int main() {
  add_device("Living Room Light", 0, 0, 0);
  add_device("Kitchen Outlet", 1, 0, 0);
  add_device("Bedroom Thermostat", 2, 0, 70);

  print_devices();

  turn_on("Living Room Light");
  set_level("Living Room Light", 50);

  turn_on("Kitchen Outlet");
  set_level("Kitchen Outlet", 100);

  turn_on("Bedroom Thermostat");
  set_level("Bedroom Thermostat", 75);

  print_devices();

  return 0;
}