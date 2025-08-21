//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>
#include <sys/ioctl.h>

#define DEV_TTY "/dev/ttyUSB0"

int main(int argc, char **argv)
{
    int fd;
    struct termios serial_settings;
    char input[256];
    char output[256];

    // Open the serial port
    fd = open(DEV_TTY, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    // Get the current serial port settings
    if (tcgetattr(fd, &serial_settings) == -1) {
        perror("tcgetattr");
        close(fd);
        return EXIT_FAILURE;
    }

    // Set the serial port settings
    serial_settings.c_cflag = B9600 | CS8 | CREAD | CLOCAL;
    serial_settings.c_lflag = 0;
    serial_settings.c_oflag = 0;
    serial_settings.c_iflag = IGNPAR;
    serial_settings.c_cc[VMIN] = 1;
    serial_settings.c_cc[VTIME] = 0;

    // Apply the serial port settings
    if (tcsetattr(fd, TCSANOW, &serial_settings) == -1) {
        perror("tcsetattr");
        close(fd);
        return EXIT_FAILURE;
    }

    // Main loop
    while (1) {
        // Read input from the user
        printf("Enter a command: ");
        fgets(input, sizeof(input), stdin);

        // Send the command to the drone
        write(fd, input, strlen(input));

        // Read the response from the drone
        read(fd, output, sizeof(output));

        // Print the response from the drone
        printf("Response from the drone: %s", output);
    }

    // Close the serial port
    close(fd);

    return EXIT_SUCCESS;
}