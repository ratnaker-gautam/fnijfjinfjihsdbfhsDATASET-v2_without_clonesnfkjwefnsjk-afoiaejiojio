//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyUSB0"

int main(int argc, char *argv[]) {
    int fd;
    struct termios options;

    // Open the serial port
    fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        printf("Error opening %s\n", DEVICE);
        exit(1);
    }

    // Get the current options for the serial port
    tcgetattr(fd, &options);

    // Set the baud rate
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    // Set the data format
    options.c_cflag = CS8 | CREAD | CLOCAL;

    // Set the input modes
    options.c_iflag = IGNPAR;

    // Set the output modes
    options.c_oflag = 0;

    // Set the control modes
    options.c_lflag = 0;

    // Set the local modes
    options.c_lflag = 0;

    // Set the new options for the serial port
    tcsetattr(fd, TCSANOW, &options);

    // Send the takeoff command
    char takeoff_command[] = "AT*REF=1,1,0,0,0\r";
    write(fd, takeoff_command, strlen(takeoff_command));

    // Close the serial port
    close(fd);

    return 0;
}