//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>

#define BAUDRATE B115200
#define DEVICE "/dev/ttyUSB0"

int main() {
    int fd;
    struct termios options;

    // Open the device
    fd = open(DEVICE, O_RDWR | O_NOCTTY);
    if (fd == -1) {
        printf("Error opening %s\n", DEVICE);
        exit(1);
    }

    // Get the current options
    tcgetattr(fd, &options);

    // Set the baud rate
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    // Set 8N1
    options.c_cflag = CS8 | CREAD | CLOCAL;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;
    options.c_cc[VTIME] = 5; // 0.5 seconds read timeout
    options.c_cc[VMIN] = 0;

    // Apply the options
    tcsetattr(fd, TCSANOW, &options);

    // Main loop
    while (1) {
        // Read input from user
        char input[100];
        fgets(input, sizeof(input), stdin);

        // Remove newline character
        input[strcspn(input, "\n")] = '\0';

        // Send command to drone
        write(fd, input, strlen(input));

        // Read response from drone
        char response[100];
        int bytes_read = read(fd, response, sizeof(response));

        // Print response
        printf("%s\n", response);

        // Check for exit command
        if (strcmp(input, "exit") == 0) {
            break;
        }
    }

    // Close the device
    close(fd);

    return 0;
}