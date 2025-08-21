//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>

#define BUF_SIZE 256

int main(int argc, char *argv[]) {
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <serial port>\n", argv[0]);
    return EXIT_FAILURE;
  }

  int fd = open(argv[1], O_RDWR | O_NOCTTY | O_NDELAY);
  if (fd < 0) {
    perror("open");
    return EXIT_FAILURE;
  }

  struct termios settings;
  tcgetattr(fd, &settings);
  cfsetispeed(&settings, B115200);
  cfsetospeed(&settings, B115200);
  settings.c_cflag |= (CLOCAL | CREAD);
  settings.c_cflag &= ~(PARENB | CSTOPB | CSIZE);
  settings.c_cflag |= CS8;
  tcsetattr(fd, TCSANOW, &settings);

  char buf[BUF_SIZE];
  while (1) {
    int n = read(fd, buf, BUF_SIZE);
    if (n < 0) {
      perror("read");
      return EXIT_FAILURE;
    }

    if (n > 0) {
      buf[n] = '\0';
      printf("%s", buf);
    }

    if (strcmp(buf, "exit\n") == 0) {
      break;
    }

    printf("> ");
    fflush(stdout);
    n = read(STDIN_FILENO, buf, BUF_SIZE);
    if (n < 0) {
      perror("read");
      return EXIT_FAILURE;
    }

    if (n > 0) {
      buf[n] = '\0';
      write(fd, buf, n);
    }
  }

  close(fd);
  return EXIT_SUCCESS;
}