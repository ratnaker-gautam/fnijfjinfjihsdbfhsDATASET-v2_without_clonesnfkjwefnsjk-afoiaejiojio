//GEMINI-pro DATASET v1.0 Category: System administration ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>

// Define the maximum number of arguments
#define MAX_ARGS 10

// Define the maximum size of a command
#define MAX_COMMAND_SIZE 1024

int main() {
  // Declare the variables
  char command[MAX_COMMAND_SIZE];
  char *args[MAX_ARGS];
  int status;

  // Print the prompt
  printf("$ ");

  // Get the command from the user
  fgets(command, MAX_COMMAND_SIZE, stdin);

  // Parse the command
  char *token = strtok(command, " ");
  int i = 0;
  while (token != NULL) {
    args[i] = token;
    i++;
    token = strtok(NULL, " ");
  }
  args[i] = NULL;

  // Fork a new process
  pid_t pid = fork();

  // If the fork() call failed, print an error message and exit
  if (pid == -1) {
    perror("fork() failed");
    exit(EXIT_FAILURE);
  }

  // If this is the child process, execute the command
  if (pid == 0) {
    // Redirect standard output to a file
    int fd = open("output.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
      perror("open() failed");
      exit(EXIT_FAILURE);
    }
    dup2(fd, 1);
    close(fd);

    // Execute the command
    if (execvp(args[0], args) == -1) {
      perror("execvp() failed");
      exit(EXIT_FAILURE);
    }
  }

  // If this is the parent process, wait for the child process to finish
  else {
    wait(&status);

    // If the child process exited with an error, print an error message
    if (WIFEXITED(status) && WEXITSTATUS(status) != 0) {
      printf("Error: %s exited with status %d\n", args[0], WEXITSTATUS(status));
    }

    // Otherwise, print the output of the command
    else {
      FILE *fp = fopen("output.txt", "r");
      if (fp == NULL) {
        perror("fopen() failed");
        exit(EXIT_FAILURE);
      }

      char buffer[1024];
      while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        printf("%s", buffer);
      }

      fclose(fp);
    }
  }

  // Print the prompt again
  printf("$ ");

  return 0;
}