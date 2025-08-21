//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <errno.h>

#define BAUDRATE B115200
#define DEVICE "/dev/ttyUSB0"

int main(void) {
    int fd;
    struct termios options;

    // Open the serial port
    fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        printf("Error: Failed to open %s\n", DEVICE);
        return 1;
    }

    // Configure the serial port
    memset(&options, 0, sizeof(options));
    options.c_cflag = BAUDRATE | CS8 | CREAD | CLOCAL;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;
    options.c_cc[VMIN] = 1;
    options.c_cc[VTIME] = 0;

    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        printf("Error: Failed to set attributes for %s\n", DEVICE);
        return 1;
    }

    // Main loop
    while (1) {
        // Read input from the drone
        char input[1024];
        int bytes_read = read(fd, input, sizeof(input));
        if (bytes_read <= 0) {
            printf("Error: Failed to read from %s\n", DEVICE);
            break;
        }

        // Process the input
        char *command = strtok(input, "\r\n");
        if (command == NULL) {
            continue;
        }

        if (strcmp(command, "GPS") == 0) {
            // Handle GPS data
        } else if (strcmp(command, "IMU") == 0) {
            // Handle IMU data
        } else if (strcmp(command, "CAMERA") == 0) {
            // Handle camera data
        } else if (strcmp(command, "BATTERY") == 0) {
            // Handle battery data
        } else {
            // Unknown command
        }
    }

    // Close the serial port
    if (close(fd)!= 0) {
        printf("Error: Failed to close %s\n", DEVICE);
        return 1;
    }

    return 0;
}