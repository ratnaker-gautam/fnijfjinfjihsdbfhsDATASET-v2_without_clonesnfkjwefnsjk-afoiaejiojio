//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>

#define BAUD_RATE B9600
#define BUFFER_SIZE 1024

int main() {
    int fd;
    struct termios options;
    char buffer[BUFFER_SIZE];

    // Open the serial port
    fd = open("/dev/ttyUSB0", O_RDWR | O_NOCTTY);
    if (fd == -1) {
        printf("Error opening serial port\n");
        return 1;
    }

    // Set the baud rate
    cfsetispeed(&options, BAUD_RATE);
    cfsetospeed(&options, BAUD_RATE);

    // Set the options for the serial port
    options.c_cflag = CS8 | CLOCAL | CREAD;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;

    // Set the options for the serial port
    tcsetattr(fd, TCSANOW, &options);

    // Loop to read and write data
    while (1) {
        // Read data from the serial port
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_read = read(fd, buffer, BUFFER_SIZE);

        // Write the data to the console
        if (bytes_read > 0) {
            printf("%s", buffer);
        }

        // Check for a command to send to the drone
        char command[BUFFER_SIZE];
        memset(command, 0, BUFFER_SIZE);
        printf("Enter command: ");
        fgets(command, BUFFER_SIZE, stdin);

        // Send the command to the drone
        write(fd, command, strlen(command));
    }

    close(fd);
    return 0;
}