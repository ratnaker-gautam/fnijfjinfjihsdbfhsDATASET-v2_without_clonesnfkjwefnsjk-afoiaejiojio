//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <errno.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyUSB0"

int main() {
    int fd;
    struct termios options;

    // Open the serial port
    fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        perror("Error opening serial port");
        exit(1);
    }

    // Get the current options for the port
    tcgetattr(fd, &options);

    // Set the baud rate
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    // Set the data bits, parity, and stop bits
    options.c_cflag |= CS8 | CREAD | CLOCAL;

    // Set the input mode flags
    options.c_iflag = IGNPAR;

    // Set the output mode flags
    options.c_oflag = 0;

    // Set the control mode flags
    options.c_lflag = 0;

    // Set the local mode flags
    options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);

    // Apply the options
    tcsetattr(fd, TCSANOW, &options);

    // Send a test message to the drone
    char message[] = "Hello, drone!\r\n";
    write(fd, message, strlen(message));

    // Close the serial port
    close(fd);

    return 0;
}