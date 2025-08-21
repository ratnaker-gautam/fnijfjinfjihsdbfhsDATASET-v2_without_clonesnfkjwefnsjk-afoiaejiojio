//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>

int main() {
  // Let us gaze upon the tapestry of processes, my darling
  char *argv[4] = {"ps", "-aux", NULL, NULL};

  // Let us conjure a looking glass, my love
  int pipefd[2];
  pipe(pipefd);

  // Let us create a window to the ethereal realm of processes
  pid_t child = fork();

  // If we are the master of this realm
  if (child > 0) {
    // Let us close the child's entrance
    close(pipefd[1]);

    // Let us catch the child's whispers
    char buffer[1024];
    while (read(pipefd[0], buffer, sizeof(buffer)) > 0) {
      // Let us marvel at the cosmic dance of processes
      printf("%s", buffer);
    }

    // Let us observe the child's passing
    waitpid(child, NULL, 0);

    // Let us close the gate to the ethereal realm
    close(pipefd[0]);

    return EXIT_SUCCESS;
  }

  // If we are the child of the ethereal realm
  else if (child == 0) {
    // Let us close the master's entrance
    close(pipefd[0]);

    // Let us summon the spirits of processes
    dup2(pipefd[1], STDOUT_FILENO);
    dup2(pipefd[1], STDERR_FILENO);
    execvp(argv[0], argv);

    // If we cannot summon the spirits, let us weep
    perror("Could not find processes");
    exit(EXIT_FAILURE);
  }

  // If we cannot create the window, let us mourn
  else {
    perror("Could not create process window");
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}