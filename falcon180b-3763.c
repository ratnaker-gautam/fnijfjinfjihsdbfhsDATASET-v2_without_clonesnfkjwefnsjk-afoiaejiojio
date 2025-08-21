//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <termios.h>
#include <errno.h>
#include <time.h>
#include <math.h>
#include <sys/ioctl.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyUSB0"
#define TIMEOUT 1000 // 1 second timeout

int main() {
    int fd;
    struct termios options;
    char buffer[1024];
    int bytes_read;
    int result;

    fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);

    if (fd == -1) {
        perror("Error opening device");
        exit(1);
    }

    result = tcgetattr(fd, &options);

    if (result == -1) {
        perror("Error getting attributes");
        exit(1);
    }

    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    options.c_cflag |= CLOCAL;
    options.c_cflag |= CREAD;
    options.c_cflag &= ~CSIZE;
    options.c_cflag |= CS8;
    options.c_cflag &= ~PARENB;
    options.c_cflag &= ~CSTOPB;
    options.c_cflag &= ~CRTSCTS;
    options.c_iflag |= INPCK;
    options.c_iflag |= IGNCR;
    options.c_iflag |= IGNBRK;
    options.c_oflag &= ~OPOST;

    result = tcsetattr(fd, TCSANOW, &options);

    if (result == -1) {
        perror("Error setting attributes");
        exit(1);
    }

    while (1) {
        bytes_read = read(fd, buffer, 1024);

        if (bytes_read <= 0) {
            perror("Error reading from device");
            exit(1);
        }

        buffer[bytes_read] = '\0';

        printf("Received data: %s\n", buffer);

        if (strstr(buffer, "Temperature")!= NULL) {
            char *temperature_str;

            temperature_str = strstr(buffer, "Temperature:");

            if (temperature_str!= NULL) {
                int temperature;

                temperature_str += 11; // skip "Temperature:"
                temperature = atoi(temperature_str);

                printf("Current temperature: %d\n", temperature);
            }
        }
    }

    close(fd);

    return 0;
}