//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: Donald Knuth
#include <stdio.h>        /* For printf() and pclose() */
#include <stdlib.h>       /* For exit() and EXIT_FAILURE */
#include <unistd.h>       /* For sleep() */
#include <termios.h>      /* For tcsetattr() and TCSANOW */
#include <fcntl.h>        /* For O_RDWR, O_NOCTTY and O_NDELAY */
#include <string.h>       /* For memset() */
#include <errno.h>        /* For errno */

const char* drone_device_path = "/dev/ttyUSB0";
int drone_device_fd;

void set_drone_device_attributes(void) {
  // Set the drone device attributes.
  struct termios drone_device_attributes;
  memset(&drone_device_attributes, 0, sizeof(drone_device_attributes));
  drone_device_attributes.c_cflag = B115200 | CS8 | CLOCAL | CREAD;
  drone_device_attributes.c_iflag = IGNPAR | IGNBRK;
  drone_device_attributes.c_oflag = 0;
  drone_device_attributes.c_lflag = 0;
  drone_device_attributes.c_cc[VMIN] = 1;
  drone_device_attributes.c_cc[VTIME] = 0;
  if (tcsetattr(drone_device_fd, TCSANOW, &drone_device_attributes) < 0) {
    perror("tcsetattr() failed");
    exit(EXIT_FAILURE);
  }
}

void open_drone_device(void) {
  // Open the drone device.
  drone_device_fd = open(drone_device_path, O_RDWR | O_NOCTTY | O_NDELAY);
  if (drone_device_fd < 0) {
    perror("open() failed");
    exit(EXIT_FAILURE);
  }
}

void send_drone_command(const char* command) {
  // Send a command to the drone.
  if (write(drone_device_fd, command, strlen(command)) < 0) {
    perror("write() failed");
    exit(EXIT_FAILURE);
  }
}

int main(void) {
  // Open the drone device.
  open_drone_device();

  // Set the drone device attributes.
  set_drone_device_attributes();

  // Send a command to the drone.
  send_drone_command("takeoff");

  // Sleep for 5 seconds.
  sleep(5);

  // Send a command to the drone.
  send_drone_command("land");

  // Close the drone device.
  close(drone_device_fd);

  return 0;
}