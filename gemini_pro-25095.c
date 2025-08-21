//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define ON 1
#define OFF 0

int main() {
  int lights[4] = {OFF, OFF, OFF, OFF};
  char input[100];
  int lightNum, state;

  printf("Welcome to the Retro Smart Home Light Control System!\n");
  printf("Available commands:\n");
  printf("  'on <light number>' to turn on a light\n");
  printf("  'off <light number>' to turn off a light\n");
  printf("  'status' to show the status of all lights\n");
  printf("  'exit' to quit the program\n");

  while (1) {
    printf("> ");
    fgets(input, sizeof(input), stdin);

    if (strncmp(input, "on ", 3) == 0) {
      lightNum = atoi(input + 3);
      if (lightNum < 1 || lightNum > 4) {
        printf("Invalid light number\n");
      } else {
        lights[lightNum - 1] = ON;
        printf("Light %d turned on\n", lightNum);
      }
    } else if (strncmp(input, "off ", 4) == 0) {
      lightNum = atoi(input + 4);
      if (lightNum < 1 || lightNum > 4) {
        printf("Invalid light number\n");
      } else {
        lights[lightNum - 1] = OFF;
        printf("Light %d turned off\n", lightNum);
      }
    } else if (strcmp(input, "status\n") == 0) {
      for (int i = 0; i < 4; i++) {
        printf("Light %d: %s\n", i + 1, lights[i] ? "ON" : "OFF");
      }
    } else if (strcmp(input, "exit\n") == 0) {
      printf("Goodbye!\n");
      exit(0);
    } else {
      printf("Invalid command\n");
    }
  }

  return 0;
}