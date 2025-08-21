//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>

#define BAUDRATE B9600
#define PATH "/dev/ttyUSB0"

int main() {
    int fd;
    struct termios options;

    // Open the serial port
    fd = open(PATH, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        perror("Error opening serial port");
        exit(1);
    }

    // Configure the serial port
    if (tcgetattr(fd, &options)!= 0) {
        perror("Error getting serial port attributes");
        exit(1);
    }

    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    options.c_cflag |= CLOCAL | CREAD;
    options.c_cflag &= ~(PARENB | CSTOPB | CSIZE);
    options.c_cflag |= CS8;

    options.c_iflag &= ~(IXON | IXOFF | IXANY);
    options.c_oflag &= ~(OPOST);

    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        perror("Error setting serial port attributes");
        exit(1);
    }

    // Main loop
    while (1) {
        // Read input from serial port
        char input[100];
        int bytes_read = read(fd, input, 100);
        if (bytes_read == -1) {
            perror("Error reading from serial port");
            exit(1);
        }

        // Process input and generate output
        char output[100];
        strcpy(output, "Received: ");
        strcat(output, input);
        strcat(output, "\n");

        // Write output to serial port
        if (write(fd, output, strlen(output))!= strlen(output)) {
            perror("Error writing to serial port");
            exit(1);
        }
    }

    return 0;
}