//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyUSB0"

int main() {
    int fd;
    struct termios options;

    // Open the serial port
    fd = open(DEVICE, O_RDWR | O_NOCTTY);
    if (fd == -1) {
        printf("Error opening %s\n", DEVICE);
        exit(1);
    }

    // Get the current options for the port
    tcgetattr(fd, &options);

    // Set the baud rate
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    // Set the options for the port
    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~(PARENB | CSTOPB | CSIZE);
    options.c_cflag |= CS8;
    options.c_iflag |= (IGNPAR | IGNBRK);
    options.c_oflag = 0;
    options.c_lflag = 0;

    // Set the new options for the port
    tcsetattr(fd, TCSANOW, &options);

    // Main loop
    while (1) {
        // Read a character from the serial port
        char c = getchar();

        // Send the character to the serial port
        write(fd, &c, 1);
    }

    // Close the serial port
    close(fd);

    return 0;
}