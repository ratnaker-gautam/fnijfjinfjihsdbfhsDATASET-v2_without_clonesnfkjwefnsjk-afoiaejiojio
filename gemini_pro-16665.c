//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGHTS 10

typedef struct {
  char name[32];
  int state;  // 0 = off, 1 = on
} light_t;

light_t lights[MAX_LIGHTS];
int num_lights = 0;

void add_light(char *name) {
  if (num_lights >= MAX_LIGHTS) {
    printf("Error: cannot add more lights\n");
    return;
  }

  strcpy(lights[num_lights].name, name);
  lights[num_lights].state = 0;
  num_lights++;
}

void print_lights() {
  for (int i = 0; i < num_lights; i++) {
    printf("%s: %s\n", lights[i].name, lights[i].state ? "on" : "off");
  }
}

void toggle_light(char *name) {
  for (int i = 0; i < num_lights; i++) {
    if (strcmp(lights[i].name, name) == 0) {
      lights[i].state = !lights[i].state;
      printf("Toggled %s to %s\n", name, lights[i].state ? "on" : "off");
      return;
    }
  }

  printf("Error: no light named %s\n", name);
}

int main() {
  add_light("kitchen");
  add_light("living room");
  add_light("bedroom");

  print_lights();

  toggle_light("kitchen");
  toggle_light("bedroom");

  print_lights();

  return 0;
}