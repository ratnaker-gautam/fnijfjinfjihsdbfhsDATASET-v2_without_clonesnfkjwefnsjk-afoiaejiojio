//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>
#include <stdbool.h>

#define BUF_SIZE 256

int main(void) {
  int fd = open("/dev/ttyUSB0", O_RDWR | O_NOCTTY);
  if (fd < 0) {
    perror("open");
    return EXIT_FAILURE;
  }

  struct termios options;
  tcgetattr(fd, &options);
  options.c_cflag |= (CREAD | CLOCAL);
  options.c_cflag &= ~PARENB;
  options.c_cflag &= ~CSTOPB;
  options.c_cflag &= ~CSIZE;
  options.c_cflag |= CS8;
  options.c_oflag &= ~OPOST;
  options.c_oflag &= ~ONLCR;
  options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);
  options.c_cc[VMIN] = 0;
  options.c_cc[VTIME] = 0;
  tcsetattr(fd, TCSANOW, &options);

  char buf[BUF_SIZE];
  while (true) {
    int n = read(fd, buf, BUF_SIZE);
    if (n < 0) {
      perror("read");
      return EXIT_FAILURE;
    }

    buf[n] = '\0';
    printf("%s", buf);

    if (strcmp(buf, "q\n") == 0) {
      break;
    }

    if (strcmp(buf, "w\n") == 0) {
      write(fd, "forward\n", strlen("forward\n"));
    }

    if (strcmp(buf, "s\n") == 0) {
      write(fd, "backward\n", strlen("backward\n"));
    }

    if (strcmp(buf, "a\n") == 0) {
      write(fd, "left\n", strlen("left\n"));
    }

    if (strcmp(buf, "d\n") == 0) {
      write(fd, "right\n", strlen("right\n"));
    }

    if (strcmp(buf, "t\n") == 0) {
      write(fd, "takeoff\n", strlen("takeoff\n"));
    }

    if (strcmp(buf, "l\n") == 0) {
      write(fd, "land\n", strlen("land\n"));
    }
  }

  close(fd);
  return EXIT_SUCCESS;
}