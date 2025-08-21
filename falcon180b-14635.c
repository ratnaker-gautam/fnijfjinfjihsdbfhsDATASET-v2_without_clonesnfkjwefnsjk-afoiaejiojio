//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyUSB0"

int main(int argc, char *argv[]) {
    int fd;
    struct termios options;

    // Open the serial device
    fd = open(DEVICE, O_RDWR | O_NOCTTY);
    if (fd == -1) {
        printf("Error opening %s\n", DEVICE);
        exit(1);
    }

    // Get the current options for the serial device
    tcgetattr(fd, &options);

    // Set the baud rate
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    // Set the data format
    options.c_cflag = CS8 | CREAD | CLOCAL;

    // Set the input mode
    options.c_iflag = IGNPAR;

    // Set the output mode
    options.c_oflag = 0;

    // Set the control mode
    options.c_cflag |= CREAD | CLOCAL;

    // Set the local mode
    options.c_lflag = 0;

    // Set the new options for the serial device
    tcsetattr(fd, TCSANOW, &options);

    // Clear the input buffer
    tcflush(fd, TCIFLUSH);

    // Send a command to the drone
    char command[20] = "takeoff\r";
    write(fd, command, strlen(command));

    // Wait for a response from the drone
    char response[50];
    memset(response, 0, sizeof(response));
    read(fd, response, sizeof(response));
    printf("Drone response: %s\n", response);

    // Close the serial device
    close(fd);

    return 0;
}