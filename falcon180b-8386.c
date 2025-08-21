//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyUSB0"

int main() {
    int fd;
    struct termios options;

    // Open the serial port
    fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        perror("Error opening serial port");
        return 1;
    }

    // Get the current options for the port
    if (tcgetattr(fd, &options)!= 0) {
        perror("Error getting serial port options");
        return 1;
    }

    // Set the baud rate
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    // Set the options for the port
    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        perror("Error setting serial port options");
        return 1;
    }

    // Main loop
    while (1) {
        // Read input from the user
        char input[100];
        printf("Enter command: ");
        if (fgets(input, 100, stdin) == NULL) {
            perror("Error reading input");
            return 1;
        }

        // Remove the newline character from the input
        input[strcspn(input, "\n")] = '\0';

        // Send the input to the drone
        if (write(fd, input, strlen(input))!= strlen(input)) {
            perror("Error writing to serial port");
            return 1;
        }
    }

    return 0;
}