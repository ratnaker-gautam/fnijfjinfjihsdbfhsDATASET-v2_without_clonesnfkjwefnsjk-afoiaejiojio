//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>

#define BAUDRATE B115200

int main(int argc, char *argv[]) {
  int fd;
  struct termios settings;
  uint8_t buffer[1024];
  int bytes_read;
  int bytes_written;

  if (argc != 2) {
    printf("Usage: %s /dev/ttyUSB0\n", argv[0]);
    return EXIT_FAILURE;
  }

  fd = open(argv[1], O_RDWR | O_NOCTTY | O_NDELAY);
  if (fd == -1) {
    perror("open");
    return EXIT_FAILURE;
  }

  if (tcgetattr(fd, &settings) == -1) {
    perror("tcgetattr");
    return EXIT_FAILURE;
  }

  cfsetospeed(&settings, BAUDRATE);
  cfsetispeed(&settings, BAUDRATE);

  settings.c_cflag |= (CLOCAL | CREAD);
  settings.c_cflag &= ~(PARENB | CSTOPB | CSIZE);
  settings.c_cflag |= CS8;

  settings.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);

  settings.c_oflag &= ~OPOST;

  if (tcsetattr(fd, TCSANOW, &settings) == -1) {
    perror("tcsetattr");
    return EXIT_FAILURE;
  }

  while (1) {
    bytes_read = read(fd, buffer, sizeof(buffer));
    if (bytes_read == -1) {
      perror("read");
      return EXIT_FAILURE;
    }

    if (bytes_read > 0) {
      printf("Received: %s\n", buffer);
    }

    bytes_written = write(fd, "Hello, drone!\n", strlen("Hello, drone!\n"));
    if (bytes_written == -1) {
      perror("write");
      return EXIT_FAILURE;
    }
  }

  close(fd);

  return EXIT_SUCCESS;
}