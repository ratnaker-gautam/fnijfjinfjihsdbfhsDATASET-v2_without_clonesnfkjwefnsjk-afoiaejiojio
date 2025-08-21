//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define KEYCODE_UP 72
#define KEYCODE_DOWN 80
#define KEYCODE_LEFT 75
#define KEYCODE_RIGHT 77

int main() {
  int fd;
  struct termios oldtio, newtio;

  // Open the serial port
  fd = open("/dev/ttyS0", O_RDWR | O_NOCTTY);
  if (fd < 0) {
    perror("open");
    return -1;
  }

  // Get the current terminal settings
  tcgetattr(fd, &oldtio);

  // Create a new terminal settings object
  newtio = oldtio;

  // Set the new terminal settings
  newtio.c_cflag &= ~ICANON;
  newtio.c_cflag &= ~ECHO;
  newtio.c_cc[VMIN] = 1;
  newtio.c_cc[VTIME] = 0;

  // Apply the new terminal settings
  tcsetattr(fd, TCSANOW, &newtio);

  // Main loop
  while (1) {
    int c;

    // Read a character from the serial port
    c = getchar();

    // Check if the character is a valid keycode
    if (c == KEYCODE_UP || c == KEYCODE_DOWN || c == KEYCODE_LEFT || c == KEYCODE_RIGHT) {
      // Send the character to the robot
      write(fd, &c, 1);
    }
  }

  // Restore the original terminal settings
  tcsetattr(fd, TCSANOW, &oldtio);

  // Close the serial port
  close(fd);

  return 0;
}