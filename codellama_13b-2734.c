//Code Llama-13B DATASET v1.0 Category: Interprocess communication ; Style: genius
// Example program that demonstrates interprocess communication
// between two processes using a pipe

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#define BUF_SIZE 100

int main(int argc, char *argv[]) {
  int pipefd[2];
  char buf[BUF_SIZE];
  pid_t pid;

  // create the pipe
  if (pipe(pipefd) == -1) {
    perror("pipe");
    exit(1);
  }

  // create the child process
  pid = fork();
  if (pid == -1) {
    perror("fork");
    exit(1);
  }

  // child process reads from the pipe
  if (pid == 0) {
    close(pipefd[1]); // close the write end of the pipe
    while (read(pipefd[0], buf, BUF_SIZE) > 0) {
      printf("Child received: %s\n", buf);
    }
    close(pipefd[0]);
    exit(0);
  }

  // parent process writes to the pipe
  close(pipefd[0]); // close the read end of the pipe
  for (int i = 0; i < 5; i++) {
    sprintf(buf, "Hello, world %d", i);
    write(pipefd[1], buf, BUF_SIZE);
    sleep(1);
  }
  close(pipefd[1]);

  // wait for the child process to terminate
  wait(NULL);

  return 0;
}