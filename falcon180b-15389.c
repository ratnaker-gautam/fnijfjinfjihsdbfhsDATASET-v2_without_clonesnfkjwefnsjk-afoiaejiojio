//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>

#define BAUD 9600
#define DEVICE "/dev/ttyS0"

int main() {
    int fd;
    struct termios options;

    // Open the serial port
    fd = open(DEVICE, O_RDWR | O_NOCTTY);
    if (fd < 0) {
        printf("Error opening %s\n", DEVICE);
        exit(1);
    }

    // Get the current options for the port
    tcgetattr(fd, &options);

    // Set the baud rate
    cfsetispeed(&options, BAUD);
    cfsetospeed(&options, BAUD);

    // Set the data format
    options.c_cflag = CS8 | CREAD | CLOCAL;

    // Set the input mode
    options.c_iflag = IGNPAR;

    // Set the output mode
    options.c_oflag = 0;

    // Set the control mode
    options.c_lflag = 0;

    // Set the local mode
    options.c_cc[VTIME] = 5;
    options.c_cc[VMIN] = 0;

    // Set the new options for the port
    tcsetattr(fd, TCSANOW, &options);

    // Main loop
    while (1) {
        // Read a character from the serial port
        char c = getchar();

        // Write the character to the serial port
        write(fd, &c, 1);
    }

    // Close the serial port
    close(fd);

    return 0;
}