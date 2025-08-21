//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>

#define BAUDRATE B115200
#define DEVICE "/dev/ttyUSB0"

void send_command(int fd, char *cmd) {
    write(fd, cmd, strlen(cmd));
    usleep(100000); // Wait for 100ms to ensure the command is sent
}

int main() {
    int fd;
    struct termios options;

    // Open the serial port
    fd = open(DEVICE, O_RDWR | O_NOCTTY);
    if (fd == -1) {
        printf("Error opening %s\n", DEVICE);
        return 1;
    }

    // Set the baud rate
    if (tcgetattr(fd, &options)!= 0) {
        printf("Error getting attributes\n");
        return 1;
    }
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);
    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        printf("Error setting attributes\n");
        return 1;
    }

    // Send the initialization commands
    send_command(fd, "AT\r");
    send_command(fd, "ATQ0\r");
    send_command(fd, "ATZ\r");

    // Start the main loop
    while (1) {
        // Send the takeoff command
        send_command(fd, "AT*REF=1,1,1,0,0\r");

        // Wait for the drone to take off
        usleep(5000000); // Wait for 5 seconds

        // Send the land command
        send_command(fd, "AT*REF=0,0,0,0,0\r");

        // Wait for the drone to land
        usleep(5000000); // Wait for 5 seconds
    }

    close(fd);
    return 0;
}