//Gemma-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_CMD_LEN 1024

typedef struct ShellState {
  char **cmd_history;
  int cmd_history_size;
  char cmd_line[MAX_CMD_LEN];
  char **argv;
  int argc;
  int exit_status;
} ShellState;

ShellState shell_state;

void shell_init() {
  shell_state.cmd_history = NULL;
  shell_state.cmd_history_size = 0;
  shell_state.cmd_line[0] = '\0';
  shell_state.argv = NULL;
  shell_state.argc = 0;
  shell_state.exit_status = 0;
}

void shell_prompt() {
  printf("$ ");
  getline(shell_state.cmd_line, MAX_CMD_LEN, stdin);
  shell_state.cmd_line[MAX_CMD_LEN - 1] = '\0';
  shell_state.argc = 0;
  shell_state.argv = NULL;
  parse_command(shell_state.cmd_line);
}

void parse_command(char *cmd_line) {
  char *token;
  char **argv = malloc(MAX_CMD_LEN * sizeof(char *));

  token = strtok(cmd_line, " ");
  while (token) {
    argv[shell_state.argc++] = token;
    token = strtok(NULL, " ");
  }

  shell_state.argv = argv;
}

int main() {
  shell_init();

  while (1) {
    shell_prompt();
  }

  return 0;
}