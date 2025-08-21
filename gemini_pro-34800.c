//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>

#define MOTORS_DEV "/dev/ttyUSB0"

int main() {
  int fd;
  struct termios options;

  // Open the serial port
  fd = open(MOTORS_DEV, O_RDWR | O_NOCTTY | O_NDELAY);
  if (fd == -1) {
    perror("open");
    return EXIT_FAILURE;
  }

  // Get the current termios settings
  if (tcgetattr(fd, &options) == -1) {
    perror("tcgetattr");
    return EXIT_FAILURE;
  }

  // Set the termios baud rate
  cfsetispeed(&options, B115200);
  cfsetospeed(&options, B115200);

  // Set the termios data format
  options.c_cflag |= (CLOCAL | CREAD);
  options.c_cflag &= ~PARENB;
  options.c_cflag &= ~CSTOPB;
  options.c_cflag &= ~CSIZE;
  options.c_cflag |= CS8;

  // Set the termios stop bits
  options.c_cflag &= ~CSTOPB;

  // Set the termios parity
  options.c_cflag &= ~PARENB;

  // Set the termios flow control
  options.c_cflag &= ~CRTSCTS;

  // Set the termios local mode
  options.c_lflag |= ICANON;

  // Set the termios input mode
  options.c_iflag |= IGNPAR;

  // Set the termios output mode
  options.c_oflag |= OPOST;

  // Set the termios control mode
  options.c_cc[VMIN] = 1;
  options.c_cc[VTIME] = 0;

  // Set the new termios settings
  if (tcsetattr(fd, TCSANOW, &options) == -1) {
    perror("tcsetattr");
    return EXIT_FAILURE;
  }

  // Send the motor control commands
  unsigned char commands[] = {
    0x80, 0x04, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, // Set motor 1 speed
    0x80, 0x05, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, // Set motor 2 speed
    0x80, 0x06, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, // Set motor 3 speed
    0x80, 0x07, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, // Set motor 4 speed
  };

  for (int i = 0; i < sizeof(commands); i++) {
    if (write(fd, &commands[i], sizeof(commands[i])) == -1) {
      perror("write");
      return EXIT_FAILURE;
    }
  }

  // Close the serial port
  close(fd);

  return EXIT_SUCCESS;
}