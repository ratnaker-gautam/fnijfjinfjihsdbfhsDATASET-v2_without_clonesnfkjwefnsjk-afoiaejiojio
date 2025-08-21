//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>

#define BAUD_RATE 9600
#define DEVICE_NAME "/dev/ttyUSB0"

int main() {
    int fd;
    struct termios options;

    // Open the serial port
    fd = open(DEVICE_NAME, O_RDWR);
    if (fd == -1) {
        printf("Error opening serial port\n");
        exit(1);
    }

    // Get the current serial port options
    tcgetattr(fd, &options);

    // Set the baud rate
    cfsetispeed(&options, BAUD_RATE);
    cfsetospeed(&options, BAUD_RATE);

    // Set the serial port options
    tcsetattr(fd, TCSANOW, &options);

    while (1) {
        // Get the current drone status
        char status[100];
        read(fd, status, sizeof(status));
        printf("Current drone status: %s\n", status);

        // Send a command to the drone
        char command[100] = "takeoff\n";
        write(fd, command, strlen(command));

        // Wait for the drone to take off
        sleep(5);

        // Send a command to the drone
        char command2[100] = "land\n";
        write(fd, command2, strlen(command2));

        // Wait for the drone to land
        sleep(5);
    }

    close(fd);
    return 0;
}