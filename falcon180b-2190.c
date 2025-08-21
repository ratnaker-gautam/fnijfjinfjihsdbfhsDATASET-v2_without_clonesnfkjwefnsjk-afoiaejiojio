//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <stdarg.h>
#include <sys/time.h>
#include <unistd.h>
#include <fcntl.h>
#include <poll.h>
#include <termios.h>

#define BAUDRATE B9600
#define DEV_NODE "/dev/ttyUSB0"
#define MAX_FRAME_SIZE 200

static int fd = -1;

void init_serial(void)
{
    struct termios options;
    memset(&options, 0, sizeof(options));

    options.c_cflag = BAUDRATE | CS8 | CLOCAL | CREAD;
    options.c_iflag = IGNPAR;

    tcsetattr(fd, TCSANOW, &options);

    tcflush(fd, TCIOFLUSH);
}

void send_frame(char *frame, int size)
{
    write(fd, frame, size);
}

int main(int argc, char **argv)
{
    fd = open(DEV_NODE, O_RDWR | O_NOCTTY);

    if (fd == -1) {
        printf("Error opening %s\n", DEV_NODE);
        return 1;
    }

    init_serial();

    struct pollfd fds[1];
    fds[0].fd = fd;
    fds[0].events = POLLIN;

    while (1) {
        int timeout = 100;
        int ret = poll(fds, 1, timeout);

        if (ret == 0) {
            continue;
        } else if (ret == -1) {
            printf("poll error\n");
            break;
        }

        if (fds[0].revents & POLLIN) {
            char buffer[MAX_FRAME_SIZE];
            int bytes_read = read(fd, buffer, MAX_FRAME_SIZE);

            if (bytes_read <= 0) {
                printf("read error\n");
                break;
            }

            printf("Received frame: %s\n", buffer);
        }
    }

    close(fd);
    return 0;
}