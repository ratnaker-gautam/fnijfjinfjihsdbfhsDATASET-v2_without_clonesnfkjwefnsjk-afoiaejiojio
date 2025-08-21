//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <termios.h>
#include <fcntl.h>
#include <unistd.h>
#include <math.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyUSB0"

int main() {
    int fd;
    struct termios options;

    fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);

    if (fd == -1) {
        perror("Error opening port");
        exit(1);
    }

    if (tcgetattr(fd, &options)!= 0) {
        perror("Error getting port settings");
        exit(2);
    }

    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~(CSIZE | PARENB);
    options.c_cflag |= CS8;
    options.c_cflag |= CSTOPB;
    options.c_cflag |= CRTSCTS;

    options.c_iflag = IGNPAR;
    options.c_oflag = 0;

    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        perror("Error setting port settings");
        exit(3);
    }

    char buf[1024];
    int n;

    while (1) {
        memset(buf, 0, sizeof(buf));
        printf("Enter command: ");
        fgets(buf, sizeof(buf), stdin);

        if (strncmp(buf, "takeoff", 7) == 0) {
            buf[7] = '\0';
            write(fd, buf, strlen(buf));
        } else if (strncmp(buf, "land", 4) == 0) {
            buf[4] = '\0';
            write(fd, buf, strlen(buf));
        } else if (strncmp(buf, "left", 4) == 0) {
            buf[4] = '\0';
            write(fd, buf, strlen(buf));
        } else if (strncmp(buf, "right", 5) == 0) {
            buf[5] = '\0';
            write(fd, buf, strlen(buf));
        } else if (strncmp(buf, "forward", 7) == 0) {
            buf[7] = '\0';
            write(fd, buf, strlen(buf));
        } else if (strncmp(buf, "backward", 8) == 0) {
            buf[8] = '\0';
            write(fd, buf, strlen(buf));
        } else {
            printf("Invalid command\n");
        }
    }

    close(fd);
    return 0;
}