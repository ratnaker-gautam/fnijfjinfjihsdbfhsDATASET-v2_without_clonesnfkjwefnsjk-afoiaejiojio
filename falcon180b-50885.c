//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <time.h>

#define BAUDRATE B9600
#define DEV_NAME "/dev/ttyUSB0"

int main() {
    int fd;
    struct termios options;

    // Open the serial port
    fd = open(DEV_NAME, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        perror("Error opening serial port");
        return 1;
    }

    // Get the current options for the serial port
    if (tcgetattr(fd, &options)!= 0) {
        perror("Error getting serial port options");
        return 1;
    }

    // Set the baud rate
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    // Set the serial port options
    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~(CSIZE | PARENB);
    options.c_cflag |= CS8;
    options.c_cflag |= CREAD | CLOCAL;
    options.c_iflag |= IGNPAR;
    options.c_oflag = 0;

    // Set the input mode
    options.c_lflag = 0;

    // Set the control mode
    options.c_cc[VTIME] = 5;
    options.c_cc[VMIN] = 1;

    // Set the new options for the serial port
    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        perror("Error setting serial port options");
        return 1;
    }

    // Main loop
    while (1) {
        // Read a line from the serial port
        char buffer[1024];
        int bytes_read = read(fd, buffer, sizeof(buffer));
        if (bytes_read <= 0) {
            perror("Error reading from serial port");
            return 1;
        }

        // Convert the buffer to a string
        buffer[bytes_read - 1] = '\0';
        printf("Received: %s\n", buffer);

        // Check if the string contains a command
        if (strstr(buffer, "ON")!= NULL) {
            // Turn on the light
            system("gpio -g write 4 1");
        } else if (strstr(buffer, "OFF")!= NULL) {
            // Turn off the light
            system("gpio -g write 4 0");
        }
    }

    close(fd);
    return 0;
}