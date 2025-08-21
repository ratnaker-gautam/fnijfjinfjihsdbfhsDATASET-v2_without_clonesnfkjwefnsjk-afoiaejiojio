//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: ultraprecise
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
        perror("open");
        exit(1);
    }

    // Get the current options for the port
    tcgetattr(fd, &options);

    // Set the baud rate
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    // Set the data format
    options.c_cflag &= ~CSIZE;
    options.c_cflag |= CS8;

    // Set the parity
    options.c_cflag &= ~PARENB;

    // Set the number of stop bits
    options.c_cflag &= ~CSTOPB;
    options.c_cflag |= CSTOPB;

    // Set the flow control
    options.c_cflag |= CRTSCTS;

    // Set the input mode
    options.c_iflag = IGNPAR;

    // Set the output mode
    options.c_oflag = 0;

    // Set the local mode
    options.c_lflag = 0;

    // Set the control mode
    options.c_cc[VTIME] = 5;
    options.c_cc[VMIN] = 0;

    // Set the new options for the port
    tcsetattr(fd, TCSANOW, &options);

    // Loop until the user presses Ctrl+C
    while (1) {
        // Read a command from the user
        char command[100];
        fgets(command, sizeof(command), stdin);

        // Remove the newline character from the command
        int length = strlen(command);
        if (length > 0 && command[length - 1] == '\n') {
            command[length - 1] = '\0';
        }

        // Send the command to the drone
        write(fd, command, strlen(command));

        // Read the response from the drone
        char response[100];
        int bytes_read = read(fd, response, sizeof(response));

        // Print the response
        printf("Response: %s\n", response);
    }

    close(fd);

    return 0;
}