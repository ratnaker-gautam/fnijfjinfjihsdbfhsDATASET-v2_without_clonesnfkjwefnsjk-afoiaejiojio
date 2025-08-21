//Gemma-7B DATASET v1.0 Category: System administration ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>

#define MAX_CMD_LEN 256

int main() {
  char cmd[MAX_CMD_LEN];
  char *argv[MAX_CMD_LEN];
  int argc;
  struct stat sb;

  printf("C System Administration Example\n");
  printf("Enter a command: ");

  fgets(cmd, MAX_CMD_LEN, stdin);
  argc = parse_command(cmd, argv);

  if (argc > 0) {
    if (stat(argv[0], &sb) == 0) {
      if (S_ISDIR(sb.st_mode)) {
        opendir(argv[0]);
      } else if (S_ISREG(sb.st_mode)) {
        execvp(argv[0], argv);
      } else {
        printf("Error: Invalid command.\n");
      }
    } else {
      printf("Error: Command not found.\n");
    }
  } else {
    printf("Error: Invalid command format.\n");
  }

  return 0;
}

int parse_command(char *cmd, char **argv) {
  int argc = 0;
  char *token;

  token = strtok(cmd, " ");
  while (token) {
    argv[argc++] = token;
    token = strtok(NULL, " ");
  }

  return argc;
}