//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <string.h>

#define BAUDRATE B115200
#define DEVICE "/dev/ttyACM0"

int main(int argc, char *argv[])
{
    int fd;
    struct termios options;
    uint8_t buf[128];
    int i;

    // Open the serial port
    fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    // Set the baud rate
    tcgetattr(fd, &options);
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);
    tcsetattr(fd, TCSANOW, &options);

    // Send a command to the drone
    strcpy((char *)buf, "command\n");
    write(fd, buf, strlen((char *)buf));

    // Read the response from the drone
    i = read(fd, buf, sizeof(buf));
    if (i == -1) {
        perror("read");
        return EXIT_FAILURE;
    }

    // Print the response from the drone
    printf("%s", buf);

    // Close the serial port
    close(fd);

    return EXIT_SUCCESS;
}