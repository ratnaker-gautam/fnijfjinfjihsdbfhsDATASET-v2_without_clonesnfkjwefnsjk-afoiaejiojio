//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LIGHTS 10

typedef struct {
  char *name;
  bool state;
} light_t;

light_t lights[MAX_LIGHTS];

void init_lights() {
  for (int i = 0; i < MAX_LIGHTS; i++) {
    lights[i].name = malloc(16);
    sprintf(lights[i].name, "Light %d", i);
    lights[i].state = false;
  }
}

void free_lights() {
  for (int i = 0; i < MAX_LIGHTS; i++) {
    free(lights[i].name);
  }
}

void print_lights() {
  for (int i = 0; i < MAX_LIGHTS; i++) {
    printf("%s: %s\n", lights[i].name, lights[i].state ? "on" : "off");
  }
  printf("\n");
}

void toggle_light(int light_num) {
  if (light_num < 0 || light_num >= MAX_LIGHTS) {
    printf("Invalid light number\n");
    return;
  }

  lights[light_num].state = !lights[light_num].state;
}

void handle_command(char *command) {
  char *light_name = strtok(command, " ");
  char *action = strtok(NULL, " ");

  if (strcmp(action, "on") == 0) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
      if (strcmp(lights[i].name, light_name) == 0) {
        toggle_light(i);
        return;
      }
    }
    printf("Light not found\n");
  } else if (strcmp(action, "off") == 0) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
      if (strcmp(lights[i].name, light_name) == 0) {
        toggle_light(i);
        return;
      }
    }
    printf("Light not found\n");
  } else {
    printf("Invalid command\n");
  }
}

int main() {
  init_lights();

  while (true) {
    char command[100];
    printf("Enter a command: ");
    fgets(command, 100, stdin);

    if (strcmp(command, "exit\n") == 0) {
      break;
    }

    handle_command(command);
    print_lights();
  }

  free_lights();
  return 0;
}