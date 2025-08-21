//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define DRONE_DEV "/dev/ttyUSB0"

int main(int argc, char **argv)
{
    int fd = open(DRONE_DEV, O_RDWR | O_NOCTTY | O_SYNC);
    if (fd < 0) {
        perror("open");
        return EXIT_FAILURE;
    }

    struct termios termios;
    tcgetattr(fd, &termios);
    cfsetispeed(&termios, B9600);
    cfsetospeed(&termios, B9600);
    termios.c_cflag &= ~PARENB;
    termios.c_cflag &= ~CSTOPB;
    termios.c_cflag &= ~CSIZE;
    termios.c_cflag |= CS8;
    termios.c_cflag |= CLOCAL;
    termios.c_cflag |= CREAD;
    termios.c_iflag &= ~(IXON | IXOFF | IXANY);
    termios.c_oflag &= ~OPOST;
    tcsetattr(fd, TCSANOW, &termios);

    uint8_t buf[16];
    while (1) {
        int n = read(fd, buf, sizeof(buf));
        if (n < 0) {
            perror("read");
            break;
        }

        printf("Received %d bytes: ", n);
        for (int i = 0; i < n; i++) {
            printf("%02X ", buf[i]);
        }
        printf("\n");

        if (buf[0] == 'A') {
            // Take off
            buf[0] = 'T';
            buf[1] = 0x01;
            buf[2] = 0x00;
            buf[3] = 0x00;
            buf[4] = 0x00;
            write(fd, buf, 5);
        } else if (buf[0] == 'D') {
            // Land
            buf[0] = 'T';
            buf[1] = 0x02;
            buf[2] = 0x00;
            buf[3] = 0x00;
            buf[4] = 0x00;
            write(fd, buf, 5);
        } else if (buf[0] == 'W') {
            // Forward
            buf[0] = 'T';
            buf[1] = 0x03;
            buf[2] = 0x01;
            buf[3] = 0x00;
            buf[4] = 0x00;
            write(fd, buf, 5);
        } else if (buf[0] == 'S') {
            // Backward
            buf[0] = 'T';
            buf[1] = 0x03;
            buf[2] = 0x02;
            buf[3] = 0x00;
            buf[4] = 0x00;
            write(fd, buf, 5);
        } else if (buf[0] == 'A') {
            // Left
            buf[0] = 'T';
            buf[1] = 0x03;
            buf[2] = 0x03;
            buf[3] = 0x00;
            buf[4] = 0x00;
            write(fd, buf, 5);
        } else if (buf[0] == 'D') {
            // Right
            buf[0] = 'T';
            buf[1] = 0x03;
            buf[2] = 0x04;
            buf[3] = 0x00;
            buf[4] = 0x00;
            write(fd, buf, 5);
        } else if (buf[0] == 'Q') {
            // Quit
            break;
        }
    }

    close(fd);
    return EXIT_SUCCESS;
}