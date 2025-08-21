//Code Llama-13B DATASET v1.0 Category: System administration ; Style: immersive
#include <stdio.h>
  #include <stdlib.h>
  #include <unistd.h>
  #include <sys/types.h>
  #include <sys/wait.h>
  #include <sys/stat.h>
  #include <fcntl.h>
  #include <string.h>
  #include <errno.h>

  int main(int argc, char *argv[]) {
      int fd;
      char buffer[1024];
      pid_t pid;
      int status;

      if (argc < 2) {
          printf("Usage: %s <file>\n", argv[0]);
          return 1;
      }

      if ((fd = open(argv[1], O_RDONLY)) == -1) {
          perror("open");
          return 1;
      }

      if ((pid = fork()) == -1) {
          perror("fork");
          return 1;
      }

      if (pid == 0) {
          // Child process
          close(fd);
          execlp("ls", "ls", "-l", argv[1], NULL);
          perror("execlp");
          return 1;
      }

      // Parent process
      wait(&status);
      close(fd);

      if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
          printf("File %s was successfully executed\n", argv[1]);
      } else {
          printf("File %s was not executed successfully\n", argv[1]);
      }

      return 0;
  }