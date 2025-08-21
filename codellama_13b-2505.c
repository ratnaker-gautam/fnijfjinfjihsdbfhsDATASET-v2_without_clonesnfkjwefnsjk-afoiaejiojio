//Code Llama-13B DATASET v1.0 Category: Interprocess communication ; Style: systematic
/*
 * IPC_example.c
 *
 * A simple example of interprocess communication using pipes.
 *
 * Author: [Your Name]
 * Date:   [Date]
 */

#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define BUFSIZE 1024

int main(void) {
  int pfd[2];
  char buf[BUFSIZE];

  // Create a pipe
  if (pipe(pfd) == -1) {
    perror("pipe");
    return 1;
  }

  // Fork a child process
  switch (fork()) {
    case -1:
      perror("fork");
      return 1;

    case 0:
      // Child process
      close(pfd[0]); // Close reading end of pipe
      snprintf(buf, BUFSIZE, "Hello from child process!\n");
      write(pfd[1], buf, strlen(buf));
      close(pfd[1]);
      exit(0);

    default:
      // Parent process
      close(pfd[1]); // Close writing end of pipe
      read(pfd[0], buf, BUFSIZE);
      printf("%s", buf);
      close(pfd[0]);
      wait(NULL);
      return 0;
  }
}