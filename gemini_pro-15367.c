//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <fcntl.h>
#include <termios.h>

// Global variables
int fd;
struct termios oldtio, newtio;

// Function to initialize serial port
void init_serial(char *port) {
  // Open serial port
  fd = open(port, O_RDWR | O_NOCTTY);
  if (fd < 0) {
    perror("Error opening serial port");
    exit(1);
  }

  // Configure serial port settings
  if (tcgetattr(fd, &oldtio) != 0) {
    perror("Error getting serial port attributes");
    exit(1);
  }
  bzero(&newtio, sizeof(newtio));
  newtio.c_cflag = B115200 | CS8 | CLOCAL | CREAD;
  newtio.c_iflag = IGNPAR | ICRNL;
  newtio.c_oflag = 0;
  newtio.c_lflag = 0;
  newtio.c_cc[VTIME] = 0;
  newtio.c_cc[VMIN] = 1;
  if (tcsetattr(fd, TCSANOW, &newtio) != 0) {
    perror("Error setting serial port attributes");
    exit(1);
  }
}

// Function to send a command to the drone
void send_command(char *command) {
  // Write the command to the serial port
  if (write(fd, command, strlen(command)) != strlen(command)) {
    perror("Error writing to serial port");
    exit(1);
  }
}

// Function to read data from the drone
char *read_data() {
  // Read data from the serial port
  char buffer[1024];
  int bytes_read = read(fd, buffer, sizeof(buffer));
  if (bytes_read < 0) {
    perror("Error reading from serial port");
    exit(1);
  }

  // Return the data as a string
  return strndup(buffer, bytes_read);
}

// Function to close the serial port
void close_serial() {
  // Restore the old serial port settings
  tcsetattr(fd, TCSANOW, &oldtio);

  // Close the serial port
  close(fd);
}

// Main function
int main(int argc, char **argv) {
  // Check if the correct number of arguments was provided
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <serial port>\n", argv[0]);
    exit(1);
  }

  // Initialize the serial port
  init_serial(argv[1]);

  // Send a command to the drone to take off
  send_command("takeoff\n");

  // Read data from the drone until it has taken off
  char *data;
  do {
    data = read_data();
  } while (strstr(data, "Altitude: 0.00m") == NULL);

  // Send a command to the drone to fly forward
  send_command("forward 1.0\n");

  // Read data from the drone until it has flown forward
  do {
    data = read_data();
  } while (strstr(data, "x: 1.00m") == NULL);

  // Send a command to the drone to fly backward
  send_command("backward 1.0\n");

  // Read data from the drone until it has flown backward
  do {
    data = read_data();
  } while (strstr(data, "x: 0.00m") == NULL);

  // Send a command to the drone to fly left
  send_command("left 1.0\n");

  // Read data from the drone until it has flown left
  do {
    data = read_data();
  } while (strstr(data, "y: 1.00m") == NULL);

  // Send a command to the drone to fly right
  send_command("right 1.0\n");

  // Read data from the drone until it has flown right
  do {
    data = read_data();
  } while (strstr(data, "y: 0.00m") == NULL);

  // Send a command to the drone to land
  send_command("land\n");

  // Close the serial port
  close_serial();

  return 0;
}