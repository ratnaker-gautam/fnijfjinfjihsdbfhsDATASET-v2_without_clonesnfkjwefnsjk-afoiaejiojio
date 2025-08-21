//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <string.h>

#define FIFO_NAME "/tmp/my_fifo"

int main() {
  int fd, child_pid;
  char buf[1024];

  // Create the FIFO
  if (mkfifo(FIFO_NAME, 0666) < 0) {
    perror("mkfifo");
    exit(1);
  }

  // Fork a child process
  child_pid = fork();
  if (child_pid < 0) {
    perror("fork");
    exit(1);
  }

  // Parent process
  if (child_pid != 0) {
    // Open the FIFO for writing
    fd = open(FIFO_NAME, O_WRONLY);
    if (fd < 0) {
      perror("open");
      exit(1);
    }

    // Write to the FIFO
    while (1) {
      printf("Enter a message to send to the child process (or 'exit' to quit): ");
      fgets(buf, sizeof(buf), stdin);

      if (strcmp(buf, "exit\n") == 0) {
        break;
      }

      if (write(fd, buf, strlen(buf)) < 0) {
        perror("write");
        exit(1);
      }
    }

    // Close the FIFO
    close(fd);

    // Wait for the child process to exit
    waitpid(child_pid, NULL, 0);
  }
  // Child process
  else {
    // Open the FIFO for reading
    fd = open(FIFO_NAME, O_RDONLY);
    if (fd < 0) {
      perror("open");
      exit(1);
    }

    // Read from the FIFO
    while (1) {
      if (read(fd, buf, sizeof(buf)) > 0) {
        printf("Message from the parent process: %s", buf);
      }
    }

    // Close the FIFO
    close(fd);
  }

  // Unlink the FIFO
  unlink(FIFO_NAME);

  return 0;
}