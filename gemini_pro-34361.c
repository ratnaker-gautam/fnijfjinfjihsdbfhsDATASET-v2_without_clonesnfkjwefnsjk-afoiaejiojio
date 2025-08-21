//GEMINI-pro DATASET v1.0 Category: System administration ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

int main() {
  // Open a file and lock it, just to show off
  int fd = open("secret_file", O_RDWR | O_CREAT, S_IRUSR | S_IWUSR);
  if (fd == -1) {
    perror("open");
    return 1;
  }

  if (flock(fd, LOCK_EX) == -1) {
    perror("flock");
    return 1;
  }

  // Do some top-secret stuff with the file
  printf("Shhh, I'm doing top-secret stuff!\n");
  sleep(5);

  // Unlock the file and close it
  if (flock(fd, LOCK_UN) == -1) {
    perror("flock");
    return 1;
  }

  if (close(fd) == -1) {
    perror("close");
    return 1;
  }

  // Now let's create a new process to do even more top-secret stuff
  pid_t child_pid = fork();
  if (child_pid == -1) {
    perror("fork");
    return 1;
  }

  if (child_pid == 0) {
    // This is the child process
    printf("I'm the child process, and I'm also doing top-secret stuff!\n");
    sleep(5);
    return 0;
  } else {
    // This is the parent process
    printf("I'm the parent process, and I'm waiting for my child to finish its top-secret stuff.\n");
    int status;
    if (waitpid(child_pid, &status, 0) == -1) {
      perror("waitpid");
      return 1;
    }

    if (WIFEXITED(status)) {
      printf("My child process exited with status %d.\n", WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
      printf("My child process was terminated by signal %d.\n", WTERMSIG(status));
    }
  }

  return 0;
}