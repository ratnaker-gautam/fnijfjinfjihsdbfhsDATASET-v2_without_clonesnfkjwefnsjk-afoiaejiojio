//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

#define PROC_STAT_PATH "/proc/stat"

int main() {
  int fd = open(PROC_STAT_PATH, O_RDONLY);
  if (fd == -1) {
    perror("open");
    return EXIT_FAILURE;
  }

  char *buf = malloc(1024);
  if (buf == NULL) {
    perror("malloc");
    return EXIT_FAILURE;
  }

  int n = read(fd, buf, 1024);
  if (n == -1) {
    perror("read");
    return EXIT_FAILURE;
  }

  close(fd);

  char *line = strtok(buf, "\n");
  while (line != NULL) {
    char *name = strtok(line, " ");
    char *state = strtok(NULL, " ");
    char *pid = strtok(NULL, " ");
    char *ppid = strtok(NULL, " ");
    char *cpu = strtok(NULL, " ");
    char *memory = strtok(NULL, " ");
    char *startTime = strtok(NULL, " ");

    printf("Name: %s\n", name);
    printf("State: %s\n", state);
    printf("PID: %s\n", pid);
    printf("PPID: %s\n", ppid);
    printf("CPU: %s\n", cpu);
    printf("Memory: %s\n", memory);
    printf("Start Time: %s\n", startTime);

    line = strtok(NULL, "\n");
  }

  free(buf);
  return EXIT_SUCCESS;
}