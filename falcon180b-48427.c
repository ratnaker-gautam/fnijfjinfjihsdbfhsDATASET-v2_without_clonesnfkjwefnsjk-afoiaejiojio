//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyACM0"

void main() {
    int fd;
    struct termios options;

    // Open the serial port
    fd = open(DEVICE, O_RDWR);
    if (fd == -1) {
        printf("Error opening serial port.\n");
        exit(1);
    }

    // Get the current options for the serial port
    tcgetattr(fd, &options);

    // Set the baud rate
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    // Set the options for the serial port
    options.c_cflag = CS8 | CLOCAL | CREAD;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;
    options.c_cc[VMIN] = 1;
    options.c_cc[VTIME] = 0;

    // Set the new options for the serial port
    tcsetattr(fd, TCSANOW, &options);

    // Loop until the user presses Ctrl-C
    while (1) {
        // Read a byte from the serial port
        char c = getchar();

        // If the user pressed Ctrl-C, exit the program
        if (c == 3) {
            printf("\nExiting...\n");
            close(fd);
            exit(0);
        }

        // Otherwise, send the byte to the serial port
        write(fd, &c, 1);
    }
}