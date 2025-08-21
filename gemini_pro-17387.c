//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_LINE_SIZE 1024

int main(int argc, char **argv) {
  int fd, ret;
  char line[MAX_LINE_SIZE];
  char *ptr;
  unsigned long long int total_time = 0;
  unsigned long long int total_count = 0;
  unsigned long long int min_time = 0;
  unsigned long long int max_time = 0;

  if (argc != 2) {
    fprintf(stderr, "Usage: %s <bootlog file>\n", argv[0]);
    return 1;
  }

  fd = open(argv[1], O_RDONLY);
  if (fd == -1) {
    perror("open");
    return 1;
  }

  while ((ret = read(fd, line, MAX_LINE_SIZE)) > 0) {
    ptr = strstr(line, "Time spent in");
    if (ptr) {
      ptr = strstr(ptr, ":");
      if (ptr) {
        total_time += atoll(ptr + 1);
        total_count++;
      }
    }
    ptr = strstr(line, "Min time spent in");
    if (ptr) {
      ptr = strstr(ptr, ":");
      if (ptr) {
        min_time = atoll(ptr + 1);
      }
    }
    ptr = strstr(line, "Max time spent in");
    if (ptr) {
      ptr = strstr(ptr, ":");
      if (ptr) {
        max_time = atoll(ptr + 1);
      }
    }
  }

  if (ret == -1) {
    perror("read");
    close(fd);
    return 1;
  }

  close(fd);

  printf("Total time spent in boot sequence: %llu ms\n", total_time);
  printf("Total count of boot events: %llu\n", total_count);
  printf("Minimum time spent in any boot event: %llu ms\n", min_time);
  printf("Maximum time spent in any boot event: %llu ms\n", max_time);

  return 0;
}