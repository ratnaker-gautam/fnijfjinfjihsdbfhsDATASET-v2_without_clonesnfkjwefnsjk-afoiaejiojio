//Gemma-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CMD_LEN 256

typedef struct Shell {
  char history[MAX_CMD_LEN];
  char prompt[MAX_CMD_LEN];
  char buffer[MAX_CMD_LEN];
  int position;
  int history_position;
} Shell;

Shell shell;

void shell_init() {
  shell.position = 0;
  shell.history_position = 0;
  strcpy(shell.prompt, "$ ");
  shell.buffer[0] = '\0';
}

void shell_prompt() {
  printf("%s", shell.prompt);
  fflush(stdout);
}

void shell_read_command() {
  shell.buffer[0] = '\0';
  shell.position = 0;
  getline(shell.buffer, MAX_CMD_LEN, stdin);
  shell.position = strlen(shell.buffer);
}

void shell_execute_command() {
  char **commands = NULL;
  int num_commands = 0;
  char *command = strtok(shell.buffer, " ");

  while (command) {
    commands = realloc(commands, (num_commands + 1) * sizeof(char *));
    commands[num_commands++] = command;
    command = strtok(NULL, " ");
  }

  for (int i = 0; i < num_commands; i++) {
    printf("Command: %s\n", commands[i]);
  }

  free(commands);
}

int main() {
  shell_init();

  while (1) {
    shell_prompt();
    shell_read_command();
    shell_execute_command();
  }

  return 0;
}