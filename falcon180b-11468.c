//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <errno.h>

#define BAUD 9600
#define DEVICE "/dev/ttyUSB0"

int main(int argc, char *argv[]) {
    int fd;
    struct termios options;
    char buffer[1024];
    int bytes_read;

    fd = open(DEVICE, O_RDWR);
    if (fd == -1) {
        perror("Error opening serial port");
        exit(EXIT_FAILURE);
    }

    if (tcgetattr(fd, &options)!= 0) {
        perror("Error getting serial port attributes");
        exit(EXIT_FAILURE);
    }

    // Set baud rate
    cfsetispeed(&options, BAUD);
    cfsetospeed(&options, BAUD);

    // Set 8N1 format
    options.c_cflag = CS8 | CREAD | CLOCAL;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;

    // Enable input and output
    options.c_lflag |= ECHO;

    // Set new serial port attributes
    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        perror("Error setting serial port attributes");
        exit(EXIT_FAILURE);
    }

    while (1) {
        memset(buffer, 0, sizeof(buffer));
        bytes_read = read(fd, buffer, sizeof(buffer));
        if (bytes_read <= 0) {
            fprintf(stderr, "Error reading from serial port\n");
            exit(EXIT_FAILURE);
        }

        printf("Received: %s", buffer);
    }

    return 0;
}