//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyUSB0"

int main() {
    int fd;
    struct termios options;

    // Open the serial port
    fd = open(DEVICE, O_RDWR | O_NOCTTY);
    if (fd == -1) {
        printf("Error opening serial port %s\n", DEVICE);
        exit(1);
    }

    // Get the current options for the serial port
    if (tcgetattr(fd, &options)!= 0) {
        printf("Error tcgetattr\n");
        exit(1);
    }

    // Set the baud rate
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    // Set the options for the serial port
    options.c_cflag = CS8 | CREAD | CLOCAL;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;

    // Set the input mode to raw
    options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);

    // Set the new options for the serial port
    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        printf("Error tcsetattr\n");
        exit(1);
    }

    // Loop through commands
    while (1) {
        char command[100];
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);

        // Send the command to the drone
        write(fd, command, strlen(command));

        // Read the response from the drone
        char response[100];
        memset(response, 0, sizeof(response));
        read(fd, response, sizeof(response));

        // Print the response
        printf("Response: %s\n", response);
    }

    close(fd);
    return 0;
}