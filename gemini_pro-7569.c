//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LIGHT_ON "ON"
#define LIGHT_OFF "OFF"

typedef struct {
  char *name;
  char *status;
} light;

light lights[] = {
  {"Kitchen", LIGHT_OFF},
  {"Living Room", LIGHT_OFF},
  {"Bedroom", LIGHT_OFF},
  {"Bathroom", LIGHT_OFF}
};

void print_lights() {
  for (int i = 0; i < 4; i++) {
    printf("%s: %s\n", lights[i].name, lights[i].status);
  }
  printf("\n");
}

void toggle_light(char *name) {
  for (int i = 0; i < 4; i++) {
    if (strcmp(lights[i].name, name) == 0) {
      if (strcmp(lights[i].status, LIGHT_ON) == 0) {
        lights[i].status = LIGHT_OFF;
      } else {
        lights[i].status = LIGHT_ON;
      }
      break;
    }
  }
}

int main() {
  char input[256];

  while (1) {
    printf("Enter a command (list, toggle, quit): ");
    fgets(input, sizeof(input), stdin);

    if (strcmp(input, "list\n") == 0) {
      print_lights();
    } else if (strcmp(input, "toggle\n") == 0) {
      printf("Enter the name of the light to toggle: ");
      fgets(input, sizeof(input), stdin);
      toggle_light(input);
    } else if (strcmp(input, "quit\n") == 0) {
      break;
    } else {
      printf("Invalid command\n");
    }
  }

  return 0;
}