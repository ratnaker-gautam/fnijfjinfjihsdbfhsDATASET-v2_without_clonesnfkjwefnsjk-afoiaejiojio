//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

// Function to check if a string is a number
int isNumber(char *str) {
  int i = 0;
  while (str[i] != '\0') {
    if (str[i] < '0' || str[i] > '9') {
      return 0;
    }
    i++;
  }
  return 1;
}

// Function to execute a command
int executeCommand(char *command) {
  char *args[100];
  int numArgs = 0;
  char *token = strtok(command, " ");
  while (token != NULL) {
    args[numArgs++] = token;
    token = strtok(NULL, " ");
  }
  args[numArgs] = NULL;

  pid_t pid = fork();
  if (pid == 0) {
    execvp(args[0], args);
    exit(EXIT_FAILURE);
  } else if (pid > 0) {
    wait(NULL);
  } else {
    perror("fork() failed");
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}

// Function to read a line from the standard input
char *readLine() {
  char *line = NULL;
  size_t len = 0;
  getline(&line, &len, stdin);
  return line;
}

// Main function
int main() {
  while (1) {
    // Print the prompt
    printf("$ ");

    // Read a line from the standard input
    char *line = readLine();

    // Check if the line is empty
    if (line == NULL || strlen(line) == 0) {
      continue;
    }

    // Check if the line is a number
    if (isNumber(line)) {
      int number = atoi(line);
      printf("%d\n", number);
    } else {
      // Execute the command
      executeCommand(line);
    }

    // Free the memory allocated for the line
    free(line);
  }

  return EXIT_SUCCESS;
}