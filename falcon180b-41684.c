//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>
#include <math.h>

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

    // Set the baud rate
    if (tcgetattr(fd, &options)!= 0) {
        perror("Error getting serial port attributes");
        exit(1);
    }
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);
    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        perror("Error setting serial port attributes");
        exit(1);
    }

    // Main loop
    while (1) {
        char buf[256];
        int nbytes;

        // Read data from the serial port
        nbytes = read(fd, buf, sizeof(buf));
        if (nbytes <= 0) {
            perror("Error reading from serial port");
            exit(1);
        }

        // Process the data
        int throttle = buf[0] - '0';
        int roll = buf[1] - '0';
        int pitch = buf[2] - '0';
        int yaw = buf[3] - '0';

        // Send commands to the drone
        char command[64];
        sprintf(command, "AT*REF=%d,%d,%d,%d\r", throttle, roll, pitch, yaw);
        write(fd, command, strlen(command));

        // Clear the buffer
        memset(buf, 0, sizeof(buf));
    }

    close(fd);
    return 0;
}