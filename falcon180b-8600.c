//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>

#define BAUDRATE B9600
#define SERIAL_DEVICE "/dev/ttyUSB0"

int main() {
    int fd;
    struct termios options;

    // Open the serial port
    fd = open(SERIAL_DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        printf("Error opening serial port\n");
        exit(1);
    }

    // Get the current options for the port
    if (tcgetattr(fd, &options)!= 0) {
        printf("Error getting serial port options\n");
        exit(1);
    }

    // Set the baud rate
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    // Set the options for the port
    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~(CSIZE | PARENB);
    options.c_cflag |= CS8;
    options.c_iflag &= ~(IGNBRK | BRKINT | PARMRK | ISTRIP | INLCR | IGNCR | ICRNL | IXON);
    options.c_oflag &= ~(OPOST | ONLCR);
    options.c_lflag &= ~(ICANON | ECHO | ECHONL | ISIG | IEXTEN);

    // Set the new options for the port
    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        printf("Error setting serial port options\n");
        exit(1);
    }

    // Write data to the serial port
    char data[] = "Hello, World!\n";
    write(fd, data, strlen(data));

    // Close the serial port
    close(fd);

    return 0;
}