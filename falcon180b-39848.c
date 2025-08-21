//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <errno.h>
#include <sys/ioctl.h>

#define BAUDRATE B115200
#define DEVICE "/dev/ttyUSB0"

int main() {
    int fd;
    struct termios options;

    // Open the device
    fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        perror("Error opening device");
        return 1;
    }

    // Get the current options for the device
    if (tcgetattr(fd, &options)!= 0) {
        perror("Error getting device attributes");
        return 1;
    }

    // Set the baud rate
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    // Set the options for the device
    options.c_cflag |= (CS8 | CREAD | CLOCAL);
    options.c_cflag &= ~(PARENB | CSTOPB | CSIZE);
    options.c_cc[VMIN] = 1;
    options.c_cc[VTIME] = 0;

    // Set the new options for the device
    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        perror("Error setting device attributes");
        return 1;
    }

    // Main loop
    while (1) {
        // Read input from the user
        char input[100];
        fgets(input, sizeof(input), stdin);

        // Remove the newline character
        input[strcspn(input, "\n")] = '\0';

        // Send the input to the device
        if (write(fd, input, strlen(input))!= strlen(input)) {
            perror("Error writing to device");
            return 1;
        }
    }

    // Close the device
    close(fd);
    return 0;
}