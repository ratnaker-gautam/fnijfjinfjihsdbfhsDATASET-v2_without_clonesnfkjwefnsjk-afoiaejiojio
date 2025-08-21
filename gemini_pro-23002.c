//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGHTS 10

typedef struct {
  char *name;
  int state; // 0 = off, 1 = on
} light;

light lights[MAX_LIGHTS];

void init_lights() {
  for (int i = 0; i < MAX_LIGHTS; i++) {
    lights[i].name = NULL;
    lights[i].state = 0;
  }
}

void add_light(char *name) {
  for (int i = 0; i < MAX_LIGHTS; i++) {
    if (lights[i].name == NULL) {
      lights[i].name = strdup(name);
      lights[i].state = 0;
      break;
    }
  }
}

void remove_light(char *name) {
  for (int i = 0; i < MAX_LIGHTS; i++) {
    if (strcmp(lights[i].name, name) == 0) {
      free(lights[i].name);
      lights[i].name = NULL;
      lights[i].state = 0;
      break;
    }
  }
}

void toggle_light(char *name) {
  for (int i = 0; i < MAX_LIGHTS; i++) {
    if (strcmp(lights[i].name, name) == 0) {
      lights[i].state = !lights[i].state;
      break;
    }
  }
}

void print_lights() {
  for (int i = 0; i < MAX_LIGHTS; i++) {
    if (lights[i].name != NULL) {
      printf("%s: %s\n", lights[i].name, lights[i].state ? "on" : "off");
    }
  }
}

int main() {
  init_lights();

  add_light("Living Room");
  add_light("Kitchen");
  add_light("Bedroom");

  toggle_light("Living Room");
  toggle_light("Bedroom");

  print_lights();

  remove_light("Kitchen");

  print_lights();

  return 0;
}