//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

int main(int argc, char *argv[]) {
  int fd, ret;
  char buf[1024];

  if (argc != 2) {
    fprintf(stderr, "Usage: %s <pid>\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  snprintf(buf, sizeof(buf), "/proc/%s/stat", argv[1]);

  if ((fd = open(buf, O_RDONLY)) == -1) {
    perror("open");
    exit(EXIT_FAILURE);
  }

  if ((ret = read(fd, buf, sizeof(buf))) == -1) {
    perror("read");
    exit(EXIT_FAILURE);
  }

  close(fd);

  char *ptr = buf;
  int i;
  for (i = 0; i < 14; i++) {
    ptr = strchr(ptr + 1, ' ');
  }

  double utime = 0.0, stime = 0.0, cutime = 0.0, cstime = 0.0;
  sscanf(ptr, "%lf %lf %lf %lf", &utime, &stime, &cutime, &cstime);

  double total_time = utime + stime + cutime + cstime;

  if (total_time == 0.0) {
    printf("CPU usage: 0.00%%\n");
  } else {
    double cpu_usage = (utime + stime) / total_time * 100.0;
    printf("CPU usage: %.2f%%\n", cpu_usage);
  }

  return EXIT_SUCCESS;
}