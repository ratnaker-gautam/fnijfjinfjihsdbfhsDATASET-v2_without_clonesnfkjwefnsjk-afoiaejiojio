//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: excited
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

    // Open the serial port
    fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        printf("Error opening %s\n", DEVICE);
        exit(1);
    }

    // Get the current options for the port
    tcgetattr(fd, &options);

    // Set the baud rate
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    // Set the data format
    options.c_cflag = CS8 | CREAD | CLOCAL;

    // Set the input mode
    options.c_iflag = IGNPAR;

    // Set the output mode
    options.c_oflag = 0;

    // Set the control mode
    options.c_cflag |= CREAD | CLOCAL;
    options.c_lflag = 0;

    // Set the local mode
    options.c_lflag = 0;

    // Set the line discipline
    options.c_line = 0;

    // Set the baud rate
    options.c_cc[VTIME] = 5;
    options.c_cc[VMIN] = 0;

    // Flush the input and output buffers
    tcflush(fd, TCIFLUSH);
    tcflush(fd, TCOFLUSH);

    // Set the new options for the port
    tcsetattr(fd, TCSANOW, &options);

    // Send commands to the drone
    char* commands[] = {"AT\r", "AT+GPSP=1\r", "AT+GPSP=0\r", "AT+GPSP=1\r", "AT+GPSP=0\r", "AT+GPSP=1\r", "AT+GPSP=0\r", "AT+GPSP=1\r", "AT+GPSP=0\r"};
    for (int i = 0; i < 9; i++) {
        write(fd, commands[i], strlen(commands[i]));
        usleep(100000);
    }

    // Close the serial port
    close(fd);

    return 0;
}