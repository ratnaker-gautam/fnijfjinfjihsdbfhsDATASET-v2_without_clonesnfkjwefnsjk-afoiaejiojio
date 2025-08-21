//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define BAUD_RATE 9600
#define SERIAL_DEVICE "/dev/ttyS0"

int main() {
    int fd;
    struct termios options;

    // Open the serial port
    fd = open(SERIAL_DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        printf("Failed to open serial port\n");
        exit(1);
    }

    // Set the baud rate
    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        printf("Failed to set baud rate\n");
        exit(1);
    }

    // Main loop
    while (1) {
        // Read input from user
        char input[100];
        printf("Enter command: ");
        fgets(input, sizeof(input), stdin);

        // Remove newline character from input
        input[strcspn(input, "\n")] = '\0';

        // Send command to drone
        write(fd, input, strlen(input));

        // Read response from drone
        char response[100];
        int bytes_read = read(fd, response, sizeof(response));

        // Print response
        if (bytes_read > 0) {
            response[bytes_read - 1] = '\0';
            printf("Response: %s\n", response);
        }
    }

    // Close the serial port
    close(fd);
    return 0;
}