//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

int main() {
  int fd, i;
  char buf[1024];
  struct stat s;

  fd = open("/proc/stat", O_RDONLY);
  if (fd < 0) {
    perror("open");
    return 1;
  }

  if (fstat(fd, &s) < 0) {
    perror("fstat");
    return 1;
  }

  if (s.st_size > sizeof(buf)) {
    fprintf(stderr, "Buffer too small (%ld bytes)\n", s.st_size);
    return 1;
  }

  if (read(fd, buf, sizeof(buf)) < 0) {
    perror("read");
    return 1;
  }

  char *line = strtok(buf, "\n");
  while (line) {
    char *field = strtok(line, " ");
    if (!strcmp(field, "cpu")) {
      for (i = 1; i < 8; i++) {
        field = strtok(NULL, " ");
        printf("%s ", field);
      }
      printf("\n");
    }
    line = strtok(NULL, "\n");
  }

  close(fd);

  return 0;
}