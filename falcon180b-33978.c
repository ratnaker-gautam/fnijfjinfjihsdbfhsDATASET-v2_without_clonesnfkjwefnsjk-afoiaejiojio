//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <errno.h>

int main() {
    int fd;
    struct termios options;
    char *port = "/dev/ttyUSB0"; // Change this to your serial port

    fd = open(port, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        perror("Error opening port");
        return 1;
    }

    if (tcgetattr(fd, &options)!= 0) {
        perror("Error getting attributes");
        return 1;
    }

    cfsetispeed(&options, B9600); // Set baud rate
    cfsetospeed(&options, B9600);

    options.c_cflag |= (CLOCAL | CREAD); // Enable receiver and ignore control lines
    options.c_cflag &= ~(CSIZE | PARENB); // Set 8-bit character size and no parity
    options.c_cflag |= CS8;

    options.c_iflag |= (IGNBRK | IGNPAR); // Ignore break and parity errors
    options.c_oflag = 0; // No output processing

    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        perror("Error setting attributes");
        return 1;
    }

    while (1) {
        char buffer[100];
        int bytes_read = read(fd, buffer, sizeof(buffer));
        if (bytes_read <= 0) {
            perror("Error reading from port");
            return 1;
        }

        buffer[bytes_read-1] = '\0'; // Add null terminator
        printf("Received message: %s\n", buffer);

        // Send a response message
        char response[] = "Drone response";
        if (write(fd, response, strlen(response))!= strlen(response)) {
            perror("Error writing to port");
            return 1;
        }
    }

    close(fd);
    return 0;
}