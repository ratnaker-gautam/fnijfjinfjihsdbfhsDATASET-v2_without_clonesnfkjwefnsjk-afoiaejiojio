//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <termios.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyUSB0"

void setup_serial(int fd) {
    struct termios options;
    tcgetattr(fd, &options);
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);
    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~(PARENB | CSTOPB | CSIZE);
    options.c_cflag |= CS8;
    options.c_iflag |= (IGNPAR | ICRNL);
    options.c_oflag &= ~OPOST;
    tcsetattr(fd, TCSANOW, &options);
}

void send_command(int fd, char* command) {
    write(fd, command, strlen(command));
    usleep(100000);
}

int main() {
    int fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        printf("Error: Unable to open %s\n", DEVICE);
        exit(1);
    }
    setup_serial(fd);

    char* takeoff_command = "AT*REF=1,1,1,1,1\r";
    send_command(fd, takeoff_command);

    char* fly_forward_command = "AT*PWM=1000,1000,2000,2000\r";
    send_command(fd, fly_forward_command);

    usleep(5000000);

    char* turn_left_command = "AT*PWM=1200,1000,2000,2000\r";
    send_command(fd, turn_left_command);

    usleep(5000000);

    char* turn_right_command = "AT*PWM=1000,1200,2000,2000\r";
    send_command(fd, turn_right_command);

    usleep(5000000);

    char* land_command = "AT*REF=0,0,0,0,0\r";
    send_command(fd, land_command);

    close(fd);
    return 0;
}