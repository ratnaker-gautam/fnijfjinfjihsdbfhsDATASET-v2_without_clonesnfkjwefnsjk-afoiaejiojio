//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyUSB0"

int main(int argc, char *argv[]) {
    int fd;
    struct termios options;

    // Open the serial port
    fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);

    if (fd == -1) {
        perror("Error opening serial port");
        exit(1);
    }

    // Get the current options for the serial port
    if (tcgetattr(fd, &options)!= 0) {
        perror("Error getting options");
        exit(1);
    }

    // Set the baud rate
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    // Set the options for the serial port
    options.c_cflag = CS8 | CLOCAL | CREAD;
    options.c_iflag = IGNBRK;
    options.c_oflag = 0;
    options.c_lflag = 0;
    options.c_cc[VMIN] = 1;
    options.c_cc[VTIME] = 0;

    // Set the new options for the serial port
    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        perror("Error setting options");
        exit(1);
    }

    // Loop forever
    while (1) {
        // Read a character from the serial port
        char c = getchar();

        // Send the character to the serial port
        if (write(fd, &c, 1)!= 1) {
            perror("Error writing to serial port");
            exit(1);
        }
    }

    return 0;
}