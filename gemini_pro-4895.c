//GEMINI-pro DATASET v1.0 Category: System administration ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/wait.h>

int main() {
  // Open a file for writing
  int fd = open("test.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
  if (fd == -1) {
    perror("open");
    return EXIT_FAILURE;
  }

  // Write some data to the file
  const char *data = "Hello, world!\n";
  if (write(fd, data, strlen(data)) == -1) {
    perror("write");
    return EXIT_FAILURE;
  }

  // Close the file
  if (close(fd) == -1) {
    perror("close");
    return EXIT_FAILURE;
  }

  // Fork a child process
  pid_t child_pid = fork();
  if (child_pid == -1) {
    perror("fork");
    return EXIT_FAILURE;
  }

  // In the child process
  if (child_pid == 0) {
    // Open the file for reading
    fd = open("test.txt", O_RDONLY);
    if (fd == -1) {
      perror("open");
      return EXIT_FAILURE;
    }

    // Read some data from the file
    char buffer[1024];
    if (read(fd, buffer, sizeof(buffer)) == -1) {
      perror("read");
      return EXIT_FAILURE;
    }

    // Print the data to the console
    printf("%s", buffer);

    // Close the file
    if (close(fd) == -1) {
      perror("close");
      return EXIT_FAILURE;
    }

    // Exit the child process
    exit(EXIT_SUCCESS);
  }

  // In the parent process
  else {
    // Wait for the child process to finish
    int status;
    if (waitpid(child_pid, &status, 0) == -1) {
      perror("waitpid");
      return EXIT_FAILURE;
    }

    // Check the exit status of the child process
    if (WIFEXITED(status)) {
      printf("Child process exited with status %d\n", WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
      printf("Child process was killed by signal %d\n", WTERMSIG(status));
    } else {
      printf("Child process exited with an unknown status\n");
    }
  }

  return EXIT_SUCCESS;
}