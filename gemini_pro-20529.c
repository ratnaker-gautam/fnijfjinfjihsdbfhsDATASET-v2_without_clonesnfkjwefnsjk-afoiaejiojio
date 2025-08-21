//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <string.h>

int main(int argc, char *argv[]) {
  int fd, i, j;
  struct stat st;
  char buf[4096];

  if (argc != 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    exit(1);
  }

  if ((fd = open(argv[1], O_RDONLY)) < 0) {
    perror("open");
    exit(1);
  }

  if (fstat(fd, &st) < 0) {
    perror("fstat");
    exit(1);
  }

  if (st.st_size > sizeof(buf)) {
    fprintf(stderr, "File too large\n");
    exit(1);
  }

  if (read(fd, buf, st.st_size) < 0) {
    perror("read");
    exit(1);
  }

  close(fd);

  for (i = 0; i < st.st_size; i++) {
    if (buf[i] == '\n') {
      buf[i] = '\0';
      printf("%s\n", buf);
      buf[i] = '\n';
    }
  }

  return 0;
}