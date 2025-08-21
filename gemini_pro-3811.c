//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <termios.h>
#include <unistd.h>
#include <string.h>

#define BAUDRATE B115200

int main() {
  int fd = open("/dev/ttyUSB0", O_RDWR | O_NOCTTY | O_NDELAY);
  if (fd < 0) {
    perror("open");
    return EXIT_FAILURE;
  }
  struct termios tty;
  if (tcgetattr(fd, &tty) < 0) {
    perror("tcgetattr");
    close(fd);
    return EXIT_FAILURE;
  }
  memset(&tty, 0, sizeof(tty));
  tty.c_cflag &= ~PARENB;
  tty.c_cflag &= ~CSTOPB;
  tty.c_cflag &= ~CSIZE;
  tty.c_cflag |= CS8;
  tty.c_cflag |= CREAD | CLOCAL;
  tty.c_lflag &= ~ICANON;
  tty.c_lflag &= ~ECHO;
  tty.c_lflag &= ~ISIG;
  tty.c_iflag &= ~(IXON | IXOFF | IXANY);
  tty.c_oflag &= ~OPOST;
  tty.c_cc[VMIN] = 0;
  tty.c_cc[VTIME] = 1;
  if (tcsetattr(fd, TCSANOW, &tty) < 0) {
    perror("tcsetattr");
    close(fd);
    return EXIT_FAILURE;
  }
  if (cfsetispeed(&tty, BAUDRATE) < 0 || cfsetospeed(&tty, BAUDRATE) < 0) {
    perror("cfsetispeed/cfsetospeed");
    close(fd);
    return EXIT_FAILURE;
  }
  char buf[1024];
  while (1) {
    int n = read(fd, buf, sizeof(buf));
    if (n < 0) {
      perror("read");
      close(fd);
      return EXIT_FAILURE;
    }
    if (n > 0) {
      buf[n] = '\0';
      printf("%s", buf);
    }
    if (strcmp(buf, "OK\r\n") == 0) {
      printf("OK\n");
    } else if (strcmp(buf, "ERROR\r\n") == 0) {
      printf("ERROR\n");
    } else if (strcmp(buf, "ACK\r\n") == 0) {
      printf("ACK\n");
    } else if (strcmp(buf, "NAK\r\n") == 0) {
      printf("NAK\n");
    } else {
      printf("Unknown response: %s\n", buf);
    }
  }
  close(fd);
  return EXIT_SUCCESS;
}