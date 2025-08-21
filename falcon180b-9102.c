//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <termios.h>
#include <errno.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyUSB0"

int main() {
    int fd;
    speed_t baudrate = BAUDRATE;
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

    cfsetispeed(&options, baudrate);
    cfsetospeed(&options, baudrate);

    options.c_cflag &= ~(CSIZE | PARENB);
    options.c_cflag |= CS8 | CREAD | CLOCAL;

    options.c_iflag &= ~(IXON | IXOFF | IXANY);

    options.c_oflag &= ~OPOST;

    tcsetattr(fd, TCSANOW, &options);

    while (1) {
        char input[100];
        int bytes_read = read(fd, input, sizeof(input));

        if (bytes_read <= 0) {
            perror("read");
            exit(1);
        }

        input[bytes_read - 1] = '\0';
        printf("Received: %s\n", input);

        if (strcmp(input, "ON") == 0) {
            system("echo 1 > /sys/class/leds/led1/brightness");
        } else if (strcmp(input, "OFF") == 0) {
            system("echo 0 > /sys/class/leds/led1/brightness");
        }
    }

    close(fd);
    return 0;
}