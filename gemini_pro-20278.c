//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>

#define DRONE_PORT "/dev/ttyACM0"
#define DRONE_BAUDRATE B115200

int main(int argc, char **argv) {
    int fd;
    struct termios term;

    // Open the drone's serial port
    fd = open(DRONE_PORT, O_RDWR | O_NOCTTY);
    if (fd < 0) {
        perror("open");
        return -1;
    }

    // Set the serial port's parameters
    tcgetattr(fd, &term);
    cfsetispeed(&term, DRONE_BAUDRATE);
    cfsetospeed(&term, DRONE_BAUDRATE);
    term.c_cflag &= ~PARENB;
    term.c_cflag &= ~CSTOPB;
    term.c_cflag &= ~CSIZE;
    term.c_cflag |= CS8;
    term.c_cflag |= CREAD;
    term.c_cflag |= CLOCAL;
    term.c_lflag &= ~ICANON;
    term.c_lflag &= ~ECHO;
    term.c_lflag &= ~ISIG;
    tcsetattr(fd, TCSANOW, &term);

    // Send a command to the drone
    char command[] = "takeoff";
    write(fd, command, strlen(command));

    // Read the response from the drone
    char response[1024];
    read(fd, response, sizeof(response));

    // Print the response from the drone
    printf("%s", response);

    // Close the serial port
    close(fd);

    return 0;
}