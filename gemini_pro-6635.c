//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: genious
#include <stdio.h>
#include <stdlib.h>

#define WRITE_END 1
#define READ_END 0

int main(void) {
  int pipefds[2];
  char message[100];

  if (pipe(pipefds) == -1) {
    perror("pipe");
    exit(1);
  }

  // Fork a child process.
  int pid = fork();

  if (pid == -1) {
    perror("fork");
    exit(1);
  }

  // In the child process.
  if (pid == 0) {
    // Close the write end of the pipe.
    close(pipefds[WRITE_END]);

    // Read from the pipe.
    while (read(pipefds[READ_END], message, sizeof(message)) > 0) {
      printf("Child received: %s\n", message);
    }

    // Close the read end of the pipe.
    close(pipefds[READ_END]);

    exit(0);
  }

  // In the parent process.
  else {
    // Close the read end of the pipe.
    close(pipefds[READ_END]);

    // Write to the pipe.
    strcpy(message, "Hello from the parent");
    write(pipefds[WRITE_END], message, sizeof(message));

    // Close the write end of the pipe.
    close(pipefds[WRITE_END]);

    // Wait for the child process to terminate.
    wait(NULL);
  }

  return 0;
}