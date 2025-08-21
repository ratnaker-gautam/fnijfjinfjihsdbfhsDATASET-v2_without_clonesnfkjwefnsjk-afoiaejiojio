//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <errno.h>

#define BAUDRATE B115200
#define DEVICE "/dev/ttyUSB0"
#define DELAY 100000

int main(int argc, char *argv[]) {
    int fd;
    struct termios options;
    char buffer[1024];

    fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        perror("Error opening serial port");
        exit(1);
    }

    if (tcgetattr(fd, &options)!= 0) {
        perror("Error getting serial port attributes");
        exit(1);
    }

    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~(CSIZE | PARENB);
    options.c_cflag |= CS8;
    options.c_cflag |= CREAD;
    options.c_cflag |= CLOCAL;

    options.c_iflag = IGNPAR;
    options.c_oflag = 0;

    options.c_lflag = 0;

    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        perror("Error setting serial port attributes");
        exit(1);
    }

    while (1) {
        memset(buffer, 0, sizeof(buffer));
        if (read(fd, buffer, sizeof(buffer)) <= 0) {
            perror("Error reading from serial port");
            exit(1);
        }

        printf("%s", buffer);
        usleep(DELAY);
    }

    close(fd);
    return 0;
}