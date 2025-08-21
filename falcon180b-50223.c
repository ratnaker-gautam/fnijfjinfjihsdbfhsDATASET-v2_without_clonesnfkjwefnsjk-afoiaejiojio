//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <termios.h>
#include <fcntl.h>
#include <errno.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyS0"

int main(void) {
    int fd;
    struct termios options;

    fd = open(DEVICE, O_RDWR | O_NOCTTY);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    if (tcgetattr(fd, &options)!= 0) {
        perror("tcgetattr");
        exit(1);
    }

    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    options.c_cflag &= ~CSIZE;
    options.c_cflag |= CS8;

    options.c_cflag &= ~PARENB;

    options.c_cflag &= ~CSTOPB;

    options.c_cflag |= CREAD | CLOCAL;

    options.c_iflag = IGNPAR;
    options.c_oflag = 0;

    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        perror("tcsetattr");
        exit(1);
    }

    while (1) {
        char cmd[100];
        char *ptr;
        int i;

        printf("Enter command: ");
        fgets(cmd, sizeof(cmd), stdin);

        ptr = strtok(cmd, " ");
        if (ptr == NULL) {
            continue;
        }

        if (strcmp(ptr, "takeoff") == 0) {
            write(fd, "takeoff\n", strlen("takeoff\n"));
        } else if (strcmp(ptr, "land") == 0) {
            write(fd, "land\n", strlen("land\n"));
        } else if (strcmp(ptr, "left") == 0) {
            write(fd, "left\n", strlen("left\n"));
        } else if (strcmp(ptr, "right") == 0) {
            write(fd, "right\n", strlen("right\n"));
        } else if (strcmp(ptr, "forward") == 0) {
            write(fd, "forward\n", strlen("forward\n"));
        } else if (strcmp(ptr, "backward") == 0) {
            write(fd, "backward\n", strlen("backward\n"));
        } else if (strcmp(ptr, "up") == 0) {
            write(fd, "up\n", strlen("up\n"));
        } else if (strcmp(ptr, "down") == 0) {
            write(fd, "down\n", strlen("down\n"));
        } else {
            printf("Invalid command\n");
        }
    }

    close(fd);
    return 0;
}