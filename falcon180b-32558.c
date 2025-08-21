//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>

#define BAUDRATE B115200
#define DEVICE "/dev/ttyUSB0"

int main(int argc, char *argv[]) {
    int fd;
    struct termios options;

    // Open the serial device
    fd = open(DEVICE, O_RDWR | O_NOCTTY);
    if (fd == -1) {
        printf("Error opening %s\n", DEVICE);
        return 1;
    }

    // Get the current options for the device
    if (tcgetattr(fd, &options)!= 0) {
        printf("Error getting attributes for %s\n", DEVICE);
        return 1;
    }

    // Set the baud rate
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    // Set the options for the device
    options.c_cflag = CS8 | CREAD | CLOCAL;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;

    // Set the input mode to raw
    options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);

    // Set the new options for the device
    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        printf("Error setting attributes for %s\n", DEVICE);
        return 1;
    }

    // Main loop
    while (1) {
        // Read input from the keyboard
        char input[64];
        fgets(input, sizeof(input), stdin);

        // Write the input to the serial device
        write(fd, input, strlen(input));

        // Read any available data from the serial device
        char buffer[64];
        int bytes_read = read(fd, buffer, sizeof(buffer));

        // Print the data to the console
        printf("%s", buffer);
    }

    // Close the serial device
    close(fd);

    return 0;
}