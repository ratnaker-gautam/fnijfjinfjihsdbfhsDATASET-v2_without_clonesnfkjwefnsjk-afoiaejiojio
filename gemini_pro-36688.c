//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

int main() {
  char line[MAX_LINE_LENGTH];
  pid_t pid;

  while (1) {
    printf("$ ");

    // Read a line from the user.
    if (fgets(line, sizeof(line), stdin) == NULL) {
      perror("fgets");
      break;
    }

    // If the user entered an empty line, continue to the next iteration.
    if (strlen(line) <= 1) {
      continue;
    }

    // Remove the newline character from the end of the line.
    line[strlen(line) - 1] = '\0';

    // Check if the user entered the "exit" command.
    if (strcmp(line, "exit") == 0) {
      break;
    }

    // If the user entered the "cd" command, change the current working directory.
    else if (strncmp(line, "cd", 2) == 0) {
      if (chdir(line + 3) == -1) {
        perror("chdir");
      }
    }

    // Otherwise, fork a child process and execute the command.
    else {
      pid = fork();
      if (pid == -1) {
        perror("fork");
        continue;
      }

      // In the child process, execute the command.
      if (pid == 0) {
        execlp(line, line, NULL);
        perror("execlp");
        exit(1);
      }

      // In the parent process, wait for the child process to finish.
      else {
        wait(NULL);
      }
    }
  }

  return 0;
}