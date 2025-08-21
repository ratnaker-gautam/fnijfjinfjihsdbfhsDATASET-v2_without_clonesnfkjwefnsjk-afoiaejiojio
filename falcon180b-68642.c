//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>

#define BAUDRATE B19200
#define DEVICE "/dev/ttyUSB0"

int main(int argc, char *argv[]) {
    int fd;
    struct termios options;

    // Open the serial port
    fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        printf("Error opening %s\n", DEVICE);
        exit(1);
    }

    // Get the current options for the port
    if (tcgetattr(fd, &options)!= 0) {
        printf("Error getting options for %s\n", DEVICE);
        exit(1);
    }

    // Set the baud rate
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    // Set the options for the port
    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        printf("Error setting options for %s\n", DEVICE);
        exit(1);
    }

    // Loop to send commands to the drone
    while (1) {
        // Get user input
        char input[100];
        printf("Enter command: ");
        fgets(input, 100, stdin);

        // Remove newline character from input
        input[strcspn(input, "\n")] = '\0';

        // Send command to drone
        write(fd, input, strlen(input));

        // Read response from drone
        char response[100];
        read(fd, response, 100);

        // Print response
        printf("Response: %s\n", response);
    }

    // Close the serial port
    close(fd);

    return 0;
}