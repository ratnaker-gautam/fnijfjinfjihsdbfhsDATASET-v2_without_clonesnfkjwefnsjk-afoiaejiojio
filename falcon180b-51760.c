//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <errno.h>
#include <sys/ioctl.h>

#define BAUD B115200
#define DEVICE "/dev/ttyUSB0"

int fd;
struct termios options;

void setup_serial() {
    fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);

    if (fd == -1) {
        printf("Error: Failed to open serial port %s\n", DEVICE);
        exit(1);
    }

    if (tcgetattr(fd, &options)!= 0) {
        printf("Error: Failed to get serial port attributes on %s\n", DEVICE);
        exit(2);
    }

    cfsetispeed(&options, BAUD);
    cfsetospeed(&options, BAUD);

    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~(CSIZE | PARENB);
    options.c_cflag |= CS8;

    options.c_iflag |= (IGNBRK | IGNPAR);
    options.c_oflag = 0;

    options.c_lflag = 0;

    tcsetattr(fd, TCSANOW, &options);
}

void send_command(char* cmd) {
    write(fd, cmd, strlen(cmd));
    write(fd, "\r", 1);
}

int main() {
    setup_serial();

    while (1) {
        char response[100];
        memset(response, 0, 100);

        send_command("AT\r");
        read(fd, response, 100);
        printf("AT response: %s\n", response);

        send_command("AT+CIPMUX=1\r");
        read(fd, response, 100);
        printf("AT+CIPMUX response: %s\n", response);

        send_command("AT+CIPMODE=1\r");
        read(fd, response, 100);
        printf("AT+CIPMODE response: %s\n", response);

        send_command("AT+CIPSTART=1,\"TCP\",\"192.168.1.100\",8080\r");
        read(fd, response, 100);
        printf("AT+CIPSTART response: %s\n", response);
    }

    close(fd);
    return 0;
}