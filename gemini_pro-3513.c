//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>
#include <termios.h>

#define BAUDRATE B115200
#define DEVNAME "/dev/ttyUSB0"
#define MAX_CMD_LENGTH 256

int main() {
  int fd;
  struct termios options;

  // Open the serial port
  fd = open(DEVNAME, O_RDWR | O_NOCTTY | O_NDELAY);
  if (fd == -1) {
    perror("open");
    return EXIT_FAILURE;
  }

  // Configure the serial port
  memset(&options, 0, sizeof(options));
  options.c_cflag = BAUDRATE | CS8 | CLOCAL | CREAD;
  options.c_iflag = IGNPAR;
  options.c_oflag = 0;
  options.c_lflag = 0;
  if (tcsetattr(fd, TCSANOW, &options) == -1) {
    perror("tcsetattr");
    return EXIT_FAILURE;
  }

  // Send a command to the robot
  char cmd[MAX_CMD_LENGTH];
  while (1) {
    printf("Enter a command: ");
    fgets(cmd, MAX_CMD_LENGTH, stdin);
    if (strcmp(cmd, "quit\n") == 0) {
      break;
    }
    if (write(fd, cmd, strlen(cmd)) == -1) {
      perror("write");
      return EXIT_FAILURE;
    }
  }

  // Close the serial port
  if (close(fd) == -1) {
    perror("close");
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}