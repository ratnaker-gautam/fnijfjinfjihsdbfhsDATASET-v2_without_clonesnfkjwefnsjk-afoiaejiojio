//Falcon2-11B DATASET v1.0 Category: Drone Remote Control ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <string.h>

int main(int argc, char *argv[]) {
    struct termios oldterm, newterm;
    int fd;

    if (argc!= 2) {
        printf("Usage: %s <COM port>\n", argv[0]);
        exit(1);
    }

    fd = open(argv[1], O_RDWR | O_NOCTTY);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    tcgetattr(fd, &oldterm);
    newterm = oldterm;
    newterm.c_iflag &= ~(ICANON | ECHO);
    tcsetattr(fd, TCSANOW, &newterm);

    while (1) {
        int c;
        char buf[1];

        if (read(fd, buf, 1) == -1) {
            perror("read");
            exit(1);
        }

        c = buf[0];

        if (c == 'p') {
            printf("Pulse activated\n");
        } else if (c == 'd') {
            printf("Drone descending\n");
        } else if (c == 'u') {
            printf("Drone ascending\n");
        } else if (c == 'r') {
            printf("Drone rotating left\n");
        } else if (c == 'l') {
            printf("Drone rotating right\n");
        } else if (c =='s') {
            printf("Drone stopping\n");
        } else {
            printf("Unknown command\n");
        }
    }

    tcsetattr(fd, TCSANOW, &oldterm);
    close(fd);

    return 0;
}