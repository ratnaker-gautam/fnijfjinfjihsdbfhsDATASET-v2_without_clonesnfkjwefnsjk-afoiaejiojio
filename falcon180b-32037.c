//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <errno.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyS0"

int main() {
    int fd;
    struct termios options;

    // Open the serial port
    if ((fd = open(DEVICE, O_RDWR | O_NOCTTY)) == -1) {
        printf("Error: Unable to open %s\n", DEVICE);
        exit(1);
    }

    // Get the current options for the port
    if (tcgetattr(fd, &options)!= 0) {
        printf("Error: Unable to get attributes for %s\n", DEVICE);
        exit(1);
    }

    // Set the baud rate
    options.c_cflag &= ~CBAUD;
    options.c_cflag |= B9600;
    options.c_cflag |= CREAD | CLOCAL;

    // Set the input/output mode
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;

    // Set the control mode
    options.c_cflag |= CREAD | CLOCAL;
    options.c_lflag = 0;

    // Set the local mode
    options.c_lflag = 0;

    // Set the timeouts
    options.c_cc[VTIME] = 5;
    options.c_cc[VMIN] = 0;

    // Set the new options for the port
    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        printf("Error: Unable to set attributes for %s\n", DEVICE);
        exit(1);
    }

    // Main loop
    while (1) {
        printf("Enter command: ");
        fflush(stdout);
        char command[100];
        fgets(command, 100, stdin);

        // Remove newline character from command
        command[strcspn(command, "\n")] = '\0';

        // Send command to drone
        write(fd, command, strlen(command));

        // Read response from drone
        char response[100];
        int bytes_read = read(fd, response, 100);
        response[bytes_read - 1] = '\0'; // Add null terminator

        // Print response
        printf("Response: %s\n", response);
    }

    return 0;
}