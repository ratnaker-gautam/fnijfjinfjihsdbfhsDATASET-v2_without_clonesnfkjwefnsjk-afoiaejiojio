//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>
#include <string.h>

int main(int argc, char *argv[]) {
    int fd, ret;
    struct termios options;
    speed_t baudrate = B115200;
    char *portname = "/dev/ttyUSB0";

    fd = open(portname, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    ret = tcgetattr(fd, &options);
    if (ret == -1) {
        perror("tcgetattr");
        return EXIT_FAILURE;
    }

    cfsetispeed(&options, baudrate);
    cfsetospeed(&options, baudrate);

    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~PARENB;
    options.c_cflag &= ~CSTOPB;
    options.c_cflag &= ~CSIZE;
    options.c_cflag |= CS8;

    options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);

    options.c_oflag &= ~OPOST;

    ret = tcsetattr(fd, TCSANOW, &options);
    if (ret == -1) {
        perror("tcsetattr");
        return EXIT_FAILURE;
    }

    write(fd, "AT&F\r", 5);
    usleep(100000);
    write(fd, "AT&D0\r", 6);
    usleep(100000);
    write(fd, "AT&C8\r", 6);
    usleep(100000);
    write(fd, "AT&L1111\r", 10);
    usleep(100000);
    write(fd, "AT*PMODE=1\r", 12);
    usleep(100000);

    while (1) {
        char buf[1024];
        int n;

        n = read(fd, buf, sizeof(buf));
        if (n == -1) {
            perror("read");
            return EXIT_FAILURE;
        }

        if (n > 0) {
            buf[n] = '\0';
            printf("%s", buf);
        }
    }

    close(fd);
    return EXIT_SUCCESS;
}