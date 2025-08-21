//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

int main() {
  pid_t pid;
  int fd;
  char buf[1024];

  pid = getpid();
  snprintf(buf, sizeof(buf), "/proc/%d/stat", pid);

  fd = open(buf, O_RDONLY);
  if (fd == -1) {
    perror("open");
    exit(EXIT_FAILURE);
  }

  read(fd, buf, sizeof(buf));
  close(fd);

  printf("STAT: %s", buf);

  snprintf(buf, sizeof(buf), "/proc/%d/cmdline", pid);

  fd = open(buf, O_RDONLY);
  if (fd == -1) {
    perror("open");
    exit(EXIT_FAILURE);
  }

  read(fd, buf, sizeof(buf));
  close(fd);

  printf("CMDLINE: %s", buf);

  snprintf(buf, sizeof(buf), "/proc/%d/status", pid);

  fd = open(buf, O_RDONLY);
  if (fd == -1) {
    perror("open");
    exit(EXIT_FAILURE);
  }

  while (read(fd, buf, sizeof(buf)) > 0) {
    printf("STATUS: %s", buf);
  }
  close(fd);

  snprintf(buf, sizeof(buf), "/proc/%d/environ", pid);

  fd = open(buf, O_RDONLY);
  if (fd == -1) {
    perror("open");
    exit(EXIT_FAILURE);
  }

  while (read(fd, buf, sizeof(buf)) > 0) {
    printf("ENVIRON: %s", buf);
  }
  close(fd);

  snprintf(buf, sizeof(buf), "/proc/%d/limits", pid);

  fd = open(buf, O_RDONLY);
  if (fd == -1) {
    perror("open");
    exit(EXIT_FAILURE);
  }

  while (read(fd, buf, sizeof(buf)) > 0) {
    printf("LIMITS: %s", buf);
  }
  close(fd);

  return 0;
}