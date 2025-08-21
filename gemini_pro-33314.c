//GEMINI-pro DATASET v1.0 Category: System administration ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

int main(int argc, char *argv[]) {
  if (argc != 2) {
    printf("Usage: %s <filename>\n", argv[0]);
    return EXIT_FAILURE;
  }

  struct stat st;
  if (stat(argv[1], &st) == -1) {
    perror("stat");
    return EXIT_FAILURE;
  }

  if (!S_ISREG(st.st_mode)) {
    printf("%s is not a regular file\n", argv[1]);
    return EXIT_FAILURE;
  }

  int fd = open(argv[1], O_RDONLY);
  if (fd == -1) {
    perror("open");
    return EXIT_FAILURE;
  }

  char buf[BUFSIZ];
  ssize_t nread;
  while ((nread = read(fd, buf, BUFSIZ)) > 0) {
    if (write(STDOUT_FILENO, buf, nread) == -1) {
      perror("write");
      return EXIT_FAILURE;
    }
  }

  if (nread == -1) {
    perror("read");
    return EXIT_FAILURE;
  }

  if (close(fd) == -1) {
    perror("close");
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}