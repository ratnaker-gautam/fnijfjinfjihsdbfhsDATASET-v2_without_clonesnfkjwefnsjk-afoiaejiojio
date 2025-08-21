//Code Llama-13B DATASET v1.0 Category: Interprocess communication ; Style: immersive
/*
 *  Interprocess Communication Example Program
 *  Author: [Your Name]
 *  Date: [Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
  int fd[2];
  char buffer[BUFFER_SIZE];

  if (pipe(fd) == -1) {
    perror("pipe");
    exit(1);
  }

  int pid = fork();

  if (pid == -1) {
    perror("fork");
    exit(1);
  }

  if (pid == 0) {
    // Child process
    close(fd[1]);
    while (1) {
      read(fd[0], buffer, BUFFER_SIZE);
      printf("Child received message: %s\n", buffer);
      sleep(1);
    }
    exit(0);
  } else {
    // Parent process
    close(fd[0]);
    while (1) {
      printf("Enter message: ");
      fgets(buffer, BUFFER_SIZE, stdin);
      write(fd[1], buffer, strlen(buffer));
      sleep(1);
    }
    exit(0);
  }

  return 0;
}