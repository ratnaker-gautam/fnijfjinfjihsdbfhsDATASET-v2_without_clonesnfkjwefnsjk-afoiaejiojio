//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>
#include <sys/wait.h>
#include <signal.h>
#include <pthread.h>

#define PIPE_BUF 1024

void* send_message(void* arg) {
  int pipefd[2];
  int status;
  char buf[PIPE_BUF];

  // Open the pipe
  if (pipe(pipefd) == -1) {
    perror("Error opening pipe");
    exit(1);
  }

  // Send a message to the remote process
  while (1) {
    memset(buf, 0, sizeof(buf));
    strcpy(buf, "Hello, world!");
    if (write(pipefd[1], buf, strlen(buf))!= strlen(buf)) {
      perror("Error writing to pipe");
      exit(1);
    }
    sleep(1);
  }

  return NULL;
}

int main() {
  int status;
  pid_t pid;

  // Create a pipe for sending messages
  int pipefd[2];
  if (pipe(pipefd) == -1) {
    perror("Error creating pipe");
    exit(1);
  }

  // Fork a child process to receive messages
  if ((pid = fork()) == -1) {
    perror("Error forking");
    exit(1);
  }
  else if (pid == 0) {
    // Close the write end of the pipe
    close(pipefd[1]);

    // Receive messages from the pipe
    char buf[PIPE_BUF];
    while (1) {
      memset(buf, 0, sizeof(buf));
      read(pipefd[0], buf, sizeof(buf));
      printf("%s\n", buf);
      sleep(1);
    }
  }

  // Wait for the child process to exit
  if (waitpid(pid, &status, 0) == -1) {
    perror("Error waiting for child process");
    exit(1);
  }

  // Create a thread to send messages
  pthread_t thread;
  if (pthread_create(&thread, NULL, send_message, NULL) == -1) {
    perror("Error creating thread");
    exit(1);
  }

  // Wait for the thread to finish
  if (pthread_join(thread, NULL) == -1) {
    perror("Error joining thread");
    exit(1);
  }

  // Close the pipe
  close(pipefd[0]);

  return 0;
}