//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/time.h>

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

    // Set the baud rate
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    // Set the options
    options.c_cflag = CS8 | CLOCAL | CREAD;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;
    options.c_cc[VMIN] = 1;
    options.c_cc[VTIME] = 5;

    // Set the new options
    tcsetattr(fd, TCSANOW, &options);

    // Send a command to the drone
    char command[20] = "takeoff\r";
    write(fd, command, strlen(command));

    // Receive data from the drone
    char data[100];
    int n = read(fd, data, sizeof(data));
    if (n < 0) {
        perror("Error reading from serial port");
        exit(1);
    } else if (n > 0) {
        data[n-1] = '\0';
        printf("Received: %s\n", data);
    }

    // Close the serial port
    close(fd);

    return 0;
}