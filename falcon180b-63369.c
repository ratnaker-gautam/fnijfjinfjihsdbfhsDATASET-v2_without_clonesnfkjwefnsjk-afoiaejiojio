//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: intelligent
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

    // Get the current options for the serial port
    if (tcgetattr(fd, &options)!= 0) {
        perror("Error getting serial port options");
        close(fd);
        exit(1);
    }

    // Set the baud rate
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    // Set the options for the serial port
    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~(CSIZE | PARENB);
    options.c_cflag |= CS8;
    options.c_cflag |= CREAD;
    options.c_lflag = 0;
    options.c_oflag = 0;
    options.c_iflag = IGNBRK;

    // Set the new options for the serial port
    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        perror("Error setting serial port options");
        close(fd);
        exit(1);
    }

    // Main loop
    while (1) {
        // Read a character from the serial port
        char ch = getchar();

        // Send the character to the drone
        write(fd, &ch, 1);
    }

    // Close the serial port
    close(fd);

    return 0;
}