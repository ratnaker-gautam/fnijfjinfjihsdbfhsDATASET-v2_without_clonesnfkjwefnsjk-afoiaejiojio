//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <errno.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyUSB0"

int main() {
    int fd;
    struct termios options;

    // Open the serial port
    fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        perror("Error opening serial port");
        exit(1);
    }

    // Get the current options for the port
    if (tcgetattr(fd, &options)!= 0) {
        perror("Error getting attributes");
        exit(1);
    }

    // Set the baud rate
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    // Set the options for the port
    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~(PARENB | PARODD | CSTOPB);
    options.c_cflag |= CS8;
    options.c_iflag &= ~(IXON | IXOFF | IXANY);
    options.c_oflag &= ~OPOST;
    options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);

    // Set the new options for the port
    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        perror("Error setting attributes");
        exit(1);
    }

    // Send a command to the drone
    char command[] = "TAKEOFF\r";
    write(fd, command, strlen(command));

    // Read the response from the drone
    char response[256];
    memset(response, 0, 256);
    read(fd, response, 256);

    // Print the response
    printf("Response: %s\n", response);

    // Close the serial port
    close(fd);

    return 0;
}