//Code Llama-13B DATASET v1.0 Category: Smart home light control ; Style: multivariable
#include <stdio.h>
  #include <stdlib.h>
  #include <string.h>

  #define MAX_LIGHTS 5
  #define MAX_COMMANDS 10

  typedef struct {
    char* name;
    int state;
  } Light;

  typedef struct {
    char* command;
    char* arguments[MAX_COMMANDS];
  } Command;

  void init_lights(Light lights[], int num_lights) {
    for (int i = 0; i < num_lights; i++) {
      lights[i].name = malloc(sizeof(char) * 10);
      lights[i].state = 0;
    }
  }

  void process_command(Light lights[], int num_lights, Command command) {
    for (int i = 0; i < num_lights; i++) {
      if (strcmp(lights[i].name, command.arguments[0]) == 0) {
        lights[i].state = command.arguments[1];
      }
    }
  }

  int main() {
    Light lights[MAX_LIGHTS];
    init_lights(lights, MAX_LIGHTS);

    Command commands[MAX_COMMANDS];
    for (int i = 0; i < MAX_COMMANDS; i++) {
      commands[i].command = malloc(sizeof(char) * 10);
      commands[i].arguments[0] = malloc(sizeof(char) * 10);
      commands[i].arguments[1] = malloc(sizeof(char) * 10);
    }

    int num_commands = 0;
    while (1) {
      char command[10];
      scanf("%s", command);

      if (strcmp(command, "exit") == 0) {
        break;
      } else if (strcmp(command, "on") == 0) {
        scanf("%s %s", commands[num_commands].command, commands[num_commands].arguments[0]);
        num_commands++;
      } else if (strcmp(command, "off") == 0) {
        scanf("%s %s", commands[num_commands].command, commands[num_commands].arguments[0]);
        num_commands++;
      }
    }

    for (int i = 0; i < num_commands; i++) {
      process_command(lights, MAX_LIGHTS, commands[i]);
    }

    for (int i = 0; i < MAX_LIGHTS; i++) {
      printf("%s: %d\n", lights[i].name, lights[i].state);
    }

    return 0;
  }