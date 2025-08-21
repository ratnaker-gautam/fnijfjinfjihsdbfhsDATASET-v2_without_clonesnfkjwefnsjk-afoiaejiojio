//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyUSB0"

int main() {
    int fd;
    struct termios options;

    fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);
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
    options.c_iflag &= ~(IXON | IXOFF | IXANY);

    tcsetattr(fd, TCSANOW, &options);

    char buffer[100];
    memset(buffer, 0, sizeof(buffer));

    while (1) {
        int n = read(fd, buffer, sizeof(buffer));
        if (n > 0) {
            buffer[n] = '\0';
            printf("Received: %s\n", buffer);

            if (strcmp(buffer, "ON") == 0) {
                system("echo 1 > /sys/class/leds/led1/brightness");
            } else if (strcmp(buffer, "OFF") == 0) {
                system("echo 0 > /sys/class/leds/led1/brightness");
            } else if (strcmp(buffer, "DIM") == 0) {
                system("echo 50 > /sys/class/leds/led1/brightness");
            } else if (strcmp(buffer, "BRIGHT") == 0) {
                system("echo 100 > /sys/class/leds/led1/brightness");
            }
        }
    }

    close(fd);
    return 0;
}