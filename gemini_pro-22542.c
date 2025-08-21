//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

#define MAX_DEVICES 10

typedef struct {
  char *name;
  int type;  // 0 = light, 1 = thermostat, 2 = other
  int state; // 0 = off, 1 = on, 2 = other
} device_t;

device_t devices[MAX_DEVICES];

void print_devices() {
  for (int i = 0; i < MAX_DEVICES; i++) {
    if (devices[i].name != NULL) {
      printf("%s: %s ", devices[i].name,
             devices[i].type == 0 ? "light" : "other");
      printf("%s\n", devices[i].state == 0 ? "off" : "on");
    }
  }
}

void add_device(char *name, int type, int state) {
  for (int i = 0; i < MAX_DEVICES; i++) {
    if (devices[i].name == NULL) {
      devices[i].name = strdup(name);
      devices[i].type = type;
      devices[i].state = state;
      break;
    }
  }
}

void remove_device(char *name) {
  for (int i = 0; i < MAX_DEVICES; i++) {
    if (strcmp(devices[i].name, name) == 0) {
      free(devices[i].name);
      devices[i].name = NULL;
      break;
    }
  }
}

void toggle_device(char *name) {
  for (int i = 0; i < MAX_DEVICES; i++) {
    if (strcmp(devices[i].name, name) == 0) {
      devices[i].state = !devices[i].state;
      break;
    }
  }
}

int main() {
  add_device("living room light", 0, 0);
  add_device("kitchen light", 0, 1);
  add_device("thermostat", 1, 21);

  print_devices();

  toggle_device("living room light");

  print_devices();

  remove_device("kitchen light");

  print_devices();

  return 0;
}