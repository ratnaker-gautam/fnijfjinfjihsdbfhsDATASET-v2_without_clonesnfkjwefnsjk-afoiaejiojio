//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>

#define DEVICE "/dev/ttyACM0"
#define BAUDRATE B115200

int main() {
    int fd;
    struct termios options;
    char buffer[1024];
    int bytes_read;

    // Open the serial port
    fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    // Configure the serial port
    tcgetattr(fd, &options);
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);
    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~PARENB;
    options.c_cflag &= ~CSTOPB;
    options.c_cflag &= ~CSIZE;
    options.c_cflag |= CS8;
    options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);
    options.c_oflag &= ~OPOST;
    tcsetattr(fd, TCSANOW, &options);

    // Send a command to the drone
    strcpy(buffer, "takeoff");
    write(fd, buffer, strlen(buffer));

    // Read the response from the drone
    bytes_read = read(fd, buffer, sizeof(buffer));
    if (bytes_read > 0) {
        printf("Response from drone: %s\n", buffer);
    }

    // Close the serial port
    close(fd);

    return EXIT_SUCCESS;
}