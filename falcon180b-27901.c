//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <termios.h>
#include <fcntl.h>
#include <sys/ioctl.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyUSB0"

int main()
{
    int fd;
    struct termios options;

    // Open the serial port
    fd = open(DEVICE, O_RDWR);
    if (fd == -1) {
        printf("Error: Unable to open %s\n", DEVICE);
        return 1;
    }

    // Get the current options for the port
    if (tcgetattr(fd, &options)!= 0) {
        printf("Error: Unable to get port settings\n");
        return 1;
    }

    // Set the baud rate
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    // Set the parity to none
    options.c_cflag &= ~PARENB;
    options.c_cflag &= ~CSTOPB;
    options.c_cflag |= CS8;

    // Set the data bits to 8
    options.c_cflag &= ~CSIZE;
    options.c_cflag |= CS8;

    // Set the number of stop bits to 1
    options.c_cflag &= ~CSTOPB;

    // Set the control mode to non-canonical input mode
    options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);

    // Set the local mode to ignore special characters
    options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);

    // Set the input mode to raw input
    options.c_iflag &= ~(INPCK | ISTRIP | IXON);

    // Set the output mode to raw output
    options.c_oflag &= ~OPOST;

    // Flush the input and output buffers
    tcflush(fd, TCIFLUSH);
    tcflush(fd, TCOFLUSH);

    // Set the new options for the port
    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        printf("Error: Unable to set port settings\n");
        return 1;
    }

    // Main loop
    while (1) {
        // Read a character from the serial port
        char c = getchar();

        // Write the character to the serial port
        if (write(fd, &c, 1)!= 1) {
            printf("Error: Unable to write to %s\n", DEVICE);
            return 1;
        }
    }

    // Close the serial port
    close(fd);
    return 0;
}