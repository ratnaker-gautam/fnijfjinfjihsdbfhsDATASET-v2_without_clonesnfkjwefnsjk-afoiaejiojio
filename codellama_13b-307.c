//Code Llama-13B DATASET v1.0 Category: System process viewer ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
  // Declare variables
  int pid;
  int status;
  char command[100];

  // Loop until user quits
  while (1) {
    // Print system process list
    system("ps -ef");

    // Get user input
    printf("Enter command: ");
    fgets(command, 100, stdin);

    // Check if command is "quit"
    if (strcmp(command, "quit") == 0) {
      break;
    }

    // Fork a new process
    pid = fork();

    // Check if fork failed
    if (pid == -1) {
      perror("fork");
      exit(1);
    }

    // Child process
    if (pid == 0) {
      // Execute command
      execlp(command, command, (char *)NULL);
      perror("execlp");
      exit(1);
    }

    // Parent process
    else {
      // Wait for child process to finish
      wait(&status);
    }
  }

  return 0;
}