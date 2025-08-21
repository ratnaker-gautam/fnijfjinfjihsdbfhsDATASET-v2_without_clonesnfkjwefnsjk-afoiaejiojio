//Gemma-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: imaginative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_CMD_LEN 256

typedef struct ShellState {
  char prompt[MAX_CMD_LEN];
  char history[MAX_CMD_LEN];
  char current_cmd[MAX_CMD_LEN];
  int history_pos;
} ShellState;

void shell_init(ShellState *state) {
  state->prompt[0] = '$';
  state->prompt[1] = ' ';
  state->history_pos = 0;
  state->current_cmd[0] = '\0';
}

void shell_prompt(ShellState *state) {
  printf("%s", state->prompt);
  fflush(stdout);
}

void shell_read_cmd(ShellState *state) {
  char *cmd = state->current_cmd;
  memset(cmd, '\0', MAX_CMD_LEN);
  fgets(cmd, MAX_CMD_LEN, stdin);
  state->history[state->history_pos++] = cmd;
}

void shell_execute(ShellState *state) {
  char *cmd = state->current_cmd;
  if (*cmd == '\0') {
    return;
  }
  // Execute command here
  printf("Command: %s\n", cmd);
  fflush(stdout);
}

int main() {
  ShellState state;
  shell_init(&state);

  while (1) {
    shell_prompt(&state);
    shell_read_cmd(&state);
    shell_execute(&state);
  }

  return 0;
}