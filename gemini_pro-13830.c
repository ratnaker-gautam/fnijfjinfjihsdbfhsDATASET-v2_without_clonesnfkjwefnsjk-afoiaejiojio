//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>

#define BAUDRATE B115200
#define DATABITS CS8
#define STOPBITS 1
#define PARITY NONE

int main(int argc, char *argv[])
{
    int fd;
    struct termios options;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <device>\n", argv[0]);
        return EXIT_FAILURE;
    }

    fd = open(argv[1], O_RDWR | O_NOCTTY);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    tcgetattr(fd, &options);
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);
    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~(PARENB | CSTOPB);
    options.c_cflag |= DATABITS;
    options.c_cflag |= (CLOCAL | CREAD);
    tcsetattr(fd, TCSANOW, &options);

    while (true) {
        char c;

        if (read(fd, &c, 1) == 1) {
            switch (c) {
            case 'w':
                printf("Forward\n");
                break;
            case 's':
                printf("Backward\n");
                break;
            case 'a':
                printf("Left\n");
                break;
            case 'd':
                printf("Right\n");
                break;
            case 'q':
                printf("Quit\n");
                tcsetattr(fd, TCSANOW, &options);
                close(fd);
                return EXIT_SUCCESS;
            default:
                printf("Unknown command\n");
            }
        }
    }

    return EXIT_SUCCESS;
}