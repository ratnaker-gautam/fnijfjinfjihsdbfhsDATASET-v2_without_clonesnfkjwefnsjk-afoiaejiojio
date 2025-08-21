//Gemma-7B DATASET v1.0 Category: System administration ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CMD_LEN 1024

typedef struct Command {
  char **argv;
  struct Command *next;
} Command;

Command **parse_commands(char *buffer) {
  Command **head = NULL;
  char *cmd_start = buffer;
  char *cmd_end = NULL;

  while (cmd_start && (cmd_end = strchr(cmd_start, '\n')) != NULL) {
    char cmd_line[MAX_CMD_LEN];
    int cmd_len = cmd_end - cmd_start;
    memcpy(cmd_line, cmd_start, cmd_len);
    cmd_line[cmd_len] = '\0';

    Command *new_command = malloc(sizeof(Command));
    new_command->argv = malloc(sizeof(char *) * (cmd_len + 1));
    new_command->argv[0] = strdup(cmd_line);

    for (int i = 1; i <= cmd_len; i++) {
      new_command->argv[i] = strdup(cmd_start + i);
    }

    new_command->next = head;
    head = new_command;
    cmd_start = cmd_end + 1;
  }

  return head;
}

int main() {
  char buffer[] = "echo hello\n"
                     "ls -l\n"
                     "pwd\n";

  Command **commands = parse_commands(buffer);

  for (Command *command = commands; command; command = command->next) {
    printf("Command: %s\n", command->argv[0]);
    for (int i = 1; command->argv[i]; i++) {
      printf("Argument: %s\n", command->argv[i]);
    }
  }

  return 0;
}