//Gemma-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HISTORY 10

char history[MAX_HISTORY][256];
int history_pos = 0;

void history_add(char *cmd) {
  if (history_pos >= MAX_HISTORY) {
    history_pos = MAX_HISTORY - 1;
  }

  strcpy(history[history_pos++], cmd);
}

void history_up(char **cmd) {
  if (history_pos > 0) {
    strcpy(*cmd, history[history_pos - 1]);
    history_pos--;
  }
}

int main() {

  char cmd[256];

  while (1) {
    printf("$ ");
    fgets(cmd, 256, stdin);

    history_add(cmd);

    // Process command
    switch (cmd[0]) {
      case 'c':
        printf("Command: %s\n", cmd);
        break;
      case 'h':
        history_up(cmd);
        printf("History: %s\n", cmd);
        break;
      default:
        printf("Unknown command: %s\n", cmd);
        break;
    }
  }

  return 0;
}