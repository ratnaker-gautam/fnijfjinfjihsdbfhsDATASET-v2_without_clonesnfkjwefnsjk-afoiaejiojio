//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>

#define BAUDRATE B115200
#define DEVICE "/dev/ttyUSB0"

int main() {
    int fd;
    struct termios options;

    // Open the serial port
    fd = open(DEVICE, O_RDWR | O_NOCTTY);
    if (fd == -1) {
        printf("Error: Unable to open %s\n", DEVICE);
        exit(1);
    }

    // Get the current options for the serial port
    tcgetattr(fd, &options);

    // Set the baud rate
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    // Set the input mode (raw input, no echo)
    options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);

    // Set the output mode (no post processing)
    options.c_oflag &= ~(OPOST);

    // Set the control mode (ignore modem signals)
    options.c_cflag &= ~(CSIZE | PARENB);
    options.c_cflag |= CS8;

    // Set the local mode (no flow control)
    options.c_cflag &= ~(CRTSCTS);

    // Set the new options for the serial port
    tcsetattr(fd, TCSANOW, &options);

    // Loop until a key is pressed
    while (1) {
        // Read a byte from the serial port
        char c;
        read(fd, &c, 1);

        // Print the byte
        printf("%c", c);
    }

    // Close the serial port
    close(fd);

    return 0;
}