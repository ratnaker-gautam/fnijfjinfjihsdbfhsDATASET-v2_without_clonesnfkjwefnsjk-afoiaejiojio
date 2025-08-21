//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

int main(int argc, char **argv) {
  int fd[2]; // Pipe for communication
  int stat; // Status of child

  // Create a pipe
  if (pipe(fd) == -1) {
    perror("pipe");
    exit(1);
  }

  // Fork a child process
  int pid = fork();

  if (pid == -1) {
    perror("fork");
    exit(1);
  }
  if (pid == 0) {
    // Child process

    // Close the read end of the pipe
    close(fd[0]);

    // Write a message to the pipe
    char message[] = "Greetings, fair maiden!\n";
    write(fd[1], message, strlen(message) + 1);

    // Close the write end of the pipe
    close(fd[1]);

    // Exit the child process
    exit(0);
  } else {
    // Parent process

    // Close the write end of the pipe
    close(fd[1]);

    // Wait for the child process to finish
    wait(&stat);

    // Read the message from the pipe
    char buffer[1024];
    read(fd[0], buffer, sizeof(buffer));

    // Print the message
    printf("%s", buffer);

    // Close the read end of the pipe
    close(fd[0]);
  }

  return 0;
}