//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyUSB0"

void setup_serial(int fd) {
    struct termios options;

    tcgetattr(fd, &options);

    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    options.c_cflag &= ~CSIZE;
    options.c_cflag |= CS8;

    options.c_cflag &= ~PARENB;

    options.c_iflag &= ~(IXON | IXOFF | IXANY);

    options.c_oflag &= ~OPOST;

    tcsetattr(fd, TCSANOW, &options);
}

void send_command(int fd, char* cmd) {
    write(fd, cmd, strlen(cmd));
    usleep(100000);
}

int main() {
    int fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);

    if (fd == -1) {
        printf("Failed to open %s\n", DEVICE);
        return 1;
    }

    setup_serial(fd);

    char* takeoff_cmd = "AT*REF=10000000,0\r";
    char* land_cmd = "AT*REF=0,0\r";
    char* forward_cmd = "AT*PCMD=1,100,0\r";
    char* backward_cmd = "AT*PCMD=1,0,100\r";
    char* left_cmd = "AT*PCMD=1,100,100\r";
    char* right_cmd = "AT*PCMD=1,-100,100\r";

    send_command(fd, takeoff_cmd);
    usleep(200000);

    send_command(fd, forward_cmd);
    usleep(1000000);

    send_command(fd, left_cmd);
    usleep(1000000);

    send_command(fd, backward_cmd);
    usleep(1000000);

    send_command(fd, right_cmd);
    usleep(1000000);

    send_command(fd, land_cmd);
    usleep(200000);

    close(fd);

    return 0;
}