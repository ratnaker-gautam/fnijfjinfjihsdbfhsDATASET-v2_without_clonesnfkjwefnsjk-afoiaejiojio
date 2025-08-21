//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>

#define BAUD 9600
#define DEVICE "/dev/ttyUSB0"

int main() {
    int fd;
    struct termios options;

    // Open the serial port
    fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        printf("Error opening %s\n", DEVICE);
        exit(1);
    }

    // Set the baud rate
    cfsetispeed(&options, BAUD);
    cfsetospeed(&options, BAUD);

    // Set the serial port options
    options.c_cflag = CS8 | CLOCAL | CREAD;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;
    options.c_cc[VMIN] = 1;
    options.c_cc[VTIME] = 0;

    // Set the serial port options
    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        printf("Error setting serial port options\n");
        exit(1);
    }

    // Main loop
    while (1) {
        // Read user input
        char input[100];
        printf("Enter command: ");
        fgets(input, sizeof(input), stdin);

        // Remove newline character
        input[strcspn(input, "\n")] = '\0';

        // Send command to drone
        write(fd, input, strlen(input));

        // Read response from drone
        char response[100];
        memset(response, 0, sizeof(response));
        read(fd, response, sizeof(response));

        // Print response
        printf("Response: %s\n", response);
    }

    // Close the serial port
    close(fd);
    return 0;
}