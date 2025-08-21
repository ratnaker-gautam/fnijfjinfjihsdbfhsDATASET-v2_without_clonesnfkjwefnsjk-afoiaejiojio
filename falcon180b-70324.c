//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <termios.h>
#include <fcntl.h>
#include <sys/ioctl.h>

#define BAUD B9600
#define DEV "/dev/ttyS0"

int main(int argc, char *argv[]) {
    int fd;
    struct termios options;

    // Open the serial port
    fd = open(DEV, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        printf("Error: Unable to open %s\n", DEV);
        exit(1);
    }

    // Get the current options for the port
    if (tcgetattr(fd, &options)!= 0) {
        printf("Error: Unable to get attributes for %s\n", DEV);
        exit(1);
    }

    // Set the baud rate
    cfsetispeed(&options, BAUD);
    cfsetospeed(&options, BAUD);

    // Set the options for the port
    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~(PARENB | CRTSCTS | CSIZE);
    options.c_cflag |= CS8;
    options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);

    // Set the new options for the port
    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        printf("Error: Unable to set attributes for %s\n", DEV);
        exit(1);
    }

    // Main loop
    while (1) {
        // Send a command to the drone
        char command[] = "TAKEOFF\r";
        write(fd, command, strlen(command));

        // Wait for a response from the drone
        char response[256];
        memset(response, 0, 256);
        int bytes_read = read(fd, response, 256);
        if (bytes_read > 0) {
            response[bytes_read - 1] = '\0';
            printf("Response: %s\n", response);
        } else {
            printf("Error: No response from drone\n");
        }

        // Pause for a second
        sleep(1);
    }

    // Close the serial port
    close(fd);
    return 0;
}