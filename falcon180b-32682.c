//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <errno.h>

#define BAUDRATE B9600
#define DEV "/dev/ttyUSB0"

int main() {
    int fd;
    int c;
    struct termios options;

    fd = open(DEV, O_RDWR);
    if (fd < 0) {
        printf("Error: Unable to open %s\n", DEV);
        exit(1);
    }

    tcgetattr(fd, &options);

    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    options.c_cflag = CS8 | CLOCAL | CREAD;
    options.c_iflag = IGNPAR;

    tcsetattr(fd, TCSANOW, &options);

    printf("Press any key to start the drone...\n");
    getchar();

    while(1) {
        write(fd, "AT+CIPSTART=\"TCP\",\"192.168.1.1\",80\r", 32);
        read(fd, &c, 1);
        usleep(200000);
        write(fd, "GET / HTTP/1.1\r\nHost: www.example.com\r\nConnection: close\r\n\r\n", 56);
        read(fd, &c, 1);
        usleep(200000);
        write(fd, "AT+CIPCLOSE=0\r", 15);
        read(fd, &c, 1);
        usleep(200000);
    }

    close(fd);
    return 0;
}