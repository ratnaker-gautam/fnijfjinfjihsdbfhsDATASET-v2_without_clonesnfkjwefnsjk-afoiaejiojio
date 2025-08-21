//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>

// Define the serial port device
#define SERIAL_PORT "/dev/ttyACM0"

// Define the baud rate
#define BAUD_RATE 9600

// Define the control characters
#define UP 'u'
#define DOWN 'd'
#define LEFT 'l'
#define RIGHT 'r'
#define TAKEOFF 't'
#define LAND 'g'

// Define the timeout value for the serial port
#define TIMEOUT 10

// Main function
int main(int argc, char *argv[]) {
  // Open the serial port
  int fd = open(SERIAL_PORT, O_RDWR | O_NOCTTY);
  if (fd < 0) {
    perror("open");
    return EXIT_FAILURE;
  }

  // Set the baud rate
  struct termios tty;
  if (tcgetattr(fd, &tty) < 0) {
    perror("tcgetattr");
    return EXIT_FAILURE;
  }

  tty.c_cflag &= ~CSIZE;
  tty.c_cflag |= CS8;
  tty.c_cflag &= ~PARENB;
  tty.c_cflag &= ~CSTOPB;
  tty.c_cflag &= ~CRTSCTS;

  tty.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);
  tty.c_oflag &= ~OPOST;

  tty.c_cc[VMIN] = 1;
  tty.c_cc[VTIME] = TIMEOUT;

  if (tcsetattr(fd, TCSANOW, &tty) < 0) {
    perror("tcsetattr");
    return EXIT_FAILURE;
  }

  // Print the welcome message
  printf("Welcome to the drone remote control program!\n");

  // Main loop
  while (1) {
    // Get the user input
    char input = getchar();

    // Send the control character to the drone
    if (write(fd, &input, 1) < 0) {
      perror("write");
      return EXIT_FAILURE;
    }

    // Print the feedback message
    switch (input) {
      case UP:
        printf("The drone is moving up.\n");
        break;
      case DOWN:
        printf("The drone is moving down.\n");
        break;
      case LEFT:
        printf("The drone is moving left.\n");
        break;
      case RIGHT:
        printf("The drone is moving right.\n");
        break;
      case TAKEOFF:
        printf("The drone is taking off.\n");
        break;
      case LAND:
        printf("The drone is landing.\n");
        break;
      default:
        printf("Invalid input.\n");
    }
  }

  // Close the serial port
  close(fd);

  return EXIT_SUCCESS;
}