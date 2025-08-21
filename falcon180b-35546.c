//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <sys/time.h>

#define BUFFER_SIZE 1024
#define BAUD_RATE B9600
#define DEVICE_NAME "/dev/ttyUSB0"

int main() {
    int fd;
    struct termios options;

    // Open the serial port
    fd = open(DEVICE_NAME, O_RDWR | O_NOCTTY);
    if (fd == -1) {
        printf("Error: Unable to open %s\n", DEVICE_NAME);
        return 1;
    }

    // Get the current options for the port
    tcgetattr(fd, &options);

    // Set the baud rate
    cfsetispeed(&options, BAUD_RATE);
    cfsetospeed(&options, BAUD_RATE);

    // Set the data size, parity, and stop bits
    options.c_cflag |= CS8 | CLOCAL | CREAD;

    // Enable hardware flow control
    options.c_cflag |= CRTSCTS;

    // Set the input mode to canonical
    options.c_lflag = ICANON | ECHO;

    // Set the timeout values
    options.c_cc[VTIME] = 5;
    options.c_cc[VMIN] = 0;

    // Set the new options for the port
    tcsetattr(fd, TCSANOW, &options);

    // Read data from the port
    char buffer[BUFFER_SIZE];
    int bytes_read;

    while (1) {
        bytes_read = read(fd, buffer, BUFFER_SIZE);
        if (bytes_read <= 0) {
            printf("Error: Unable to read from %s\n", DEVICE_NAME);
            break;
        }

        buffer[bytes_read] = '\0';
        printf("%s", buffer);
    }

    // Close the serial port
    close(fd);

    return 0;
}