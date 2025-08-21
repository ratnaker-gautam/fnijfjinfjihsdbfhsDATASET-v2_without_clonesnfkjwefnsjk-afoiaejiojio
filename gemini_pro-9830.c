//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: medieval
// By the grace of the code weaver, I present thee a shell in the tongue of yore

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

#define BUFFER_SIZE 1024

// A humble function to spawn a new process
int spawn_process(char **args) {
  pid_t pid = fork();
  if (pid == 0) {
    // The child process
    if (execvp(args[0], args) == -1) {
      perror("Execvp failed");
      exit(EXIT_FAILURE);
    }
  } else if (pid > 0) {
    // The parent process
    int status;
    waitpid(pid, &status, 0);
  } else {
    // Fork failed
    perror("Fork failed");
  }
  return 1;
}

// The main loop where we await the user's commands
int main() {
  char buffer[BUFFER_SIZE];

  while (1) {
    // Display a command prompt
    printf("Thy bidding, fair user? ");
    fgets(buffer, BUFFER_SIZE, stdin);

    // Parse the command
    char *args[BUFFER_SIZE / 2];
    char *token = strtok(buffer, " ");
    int i = 0;
    while (token != NULL) {
      args[i] = token;
      token = strtok(NULL, " ");
      i++;
    }
    args[i] = NULL;

    // Check if the command is valid
    if (args[0] == NULL) {
      continue;
    }

    // Execute the command
    if (strcmp(args[0], "exit") == 0) {
      // Farewell, weary traveler
      printf("May thy journey end in peace.\n");
      exit(EXIT_SUCCESS);
    } else {
      spawn_process(args);
    }
  }

  return 0;
}