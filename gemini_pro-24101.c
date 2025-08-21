//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LIGHT_ON "ON"
#define LIGHT_OFF "OFF"

typedef struct {
  char *name;
  char *state;
} light;

void toggle_light(light *l) {
  if (strcmp(l->state, LIGHT_ON) == 0) {
    l->state = LIGHT_OFF;
  } else {
    l->state = LIGHT_ON;
  }
}

int main() {
  light lights[3] = {
    { .name = "Kitchen", .state = LIGHT_OFF },
    { .name = "Living Room", .state = LIGHT_ON },
    { .name = "Bedroom", .state = LIGHT_OFF }
  };

  char input[100];
  while (1) {
    printf("Welcome to the Future Home Lighting System!\n");
    printf("Available Lights:\n");
    for (int i = 0; i < 3; i++) {
      printf("  %s: %s\n", lights[i].name, lights[i].state);
    }
    printf("Enter a command (light name or exit): ");
    fgets(input, 100, stdin);
    input[strcspn(input, "\n")] = 0;

    if (strcmp(input, "exit") == 0) {
      printf("Exiting the system...\n");
      break;
    } else {
      for (int i = 0; i < 3; i++) {
        if (strcmp(input, lights[i].name) == 0) {
          toggle_light(&lights[i]);
          printf("%s is now %s.\n", lights[i].name, lights[i].state);
          break;
        }
      }
    }
  }

  return 0;
}