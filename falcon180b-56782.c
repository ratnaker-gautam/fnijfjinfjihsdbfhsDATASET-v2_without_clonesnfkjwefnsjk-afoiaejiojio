//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyUSB0"

int main() {
    int fd;
    struct termios options;

    // Open the serial port
    fd = open(DEVICE, O_RDWR);
    if (fd == -1) {
        printf("Error opening %s\n", DEVICE);
        exit(1);
    }

    // Get the current options for the port
    tcgetattr(fd, &options);

    // Set the baud rate
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    // Set the data format
    options.c_cflag = CS8 | CREAD | CLOCAL;

    // Set the flow control
    options.c_cflag |= CRTSCTS;

    // Set the input mode
    options.c_iflag = IGNPAR;

    // Set the output mode
    options.c_oflag = 0;

    // Set the control mode
    options.c_lflag = 0;

    // Set the local mode
    options.c_lflag |= ECHO | ECHOE | ECHOK | ECHONL;

    // Apply the options
    tcsetattr(fd, TCSANOW, &options);

    // Read data from the port
    char buffer[1024];
    while (1) {
        int bytes_read = read(fd, buffer, sizeof(buffer));
        if (bytes_read <= 0) {
            printf("Error reading from %s\n", DEVICE);
            exit(1);
        }
        buffer[bytes_read] = '\0';
        printf("Received: %s", buffer);
    }

    close(fd);
    return 0;
}