//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
  int child_pid, read_pipe[2], write_pipe[2];
  char buffer[1024];

  child_pid = fork();

  if (child_pid == 0) {
    // Child process
    close(0);
    dup2(read_pipe[0], 0);
    dup2(write_pipe[1], 1);
    dup2(write_pipe[1], 2);

    execve("cat", NULL, NULL);
  } else if (child_pid > 0) {
    // Parent process

    // Close unused file descriptors
    close(read_pipe[1]);
    close(write_pipe[0]);

    // Create pipes for communication
    pipe(read_pipe);
    pipe(write_pipe);

    // Redirect stdout to the read end of the pipe
    close(1);
    dup2(read_pipe[0], 1);

    // Redirect stdin to the write end of the pipe
    close(0);
    dup2(write_pipe[1], 0);

    // Write data to the write end of the pipe
    write(write_pipe[1], "Hello from parent!\n", 19);

    // Read data from the read end of the pipe
    read(read_pipe[0], buffer, 1024);

    printf("Received from child: %s\n", buffer);
  } else {
    perror("fork");
  }

  return 0;
}