//Code Llama-13B DATASET v1.0 Category: Interprocess communication ; Style: immersive
#include <stdio.h>
  #include <unistd.h>
  #include <sys/types.h>
  #include <sys/wait.h>
  #include <stdlib.h>
  #include <string.h>

  int main() {
    int fd[2];
    pid_t pid;
    char buf[256];
    char* message = "Hello from parent";

    // create a pipe
    if (pipe(fd) == -1) {
      perror("pipe");
      exit(1);
    }

    // fork a child process
    pid = fork();
    if (pid < 0) {
      perror("fork");
      exit(1);
    }

    // parent process
    if (pid > 0) {
      // close the reading end of the pipe
      close(fd[0]);

      // write the message to the pipe
      write(fd[1], message, strlen(message));

      // wait for the child process to exit
      wait(NULL);
    }

    // child process
    if (pid == 0) {
      // close the writing end of the pipe
      close(fd[1]);

      // read the message from the pipe
      read(fd[0], buf, 256);

      // print the message
      printf("Received message: %s\n", buf);
    }

    return 0;
  }