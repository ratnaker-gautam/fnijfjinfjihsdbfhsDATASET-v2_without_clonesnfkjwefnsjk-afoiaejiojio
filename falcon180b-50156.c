//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <stdint.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>

#define BAUD_RATE 9600
#define PI 3.14159265358979323846

struct drone_data {
    double x;
    double y;
    double z;
    double roll;
    double pitch;
    double yaw;
};

void send_data(int fd, struct drone_data data) {
    char buffer[64];
    int n;
    sprintf(buffer, "x=%f,y=%f,z=%f,roll=%f,pitch=%f,yaw=%f\n", data.x, data.y, data.z, data.roll, data.pitch, data.yaw);
    n = write(fd, buffer, strlen(buffer));
}

int main() {
    int fd;
    struct termios options;
    struct drone_data data;

    fd = open("/dev/ttyACM0", O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        printf("Error opening serial port\n");
        return 1;
    }

    tcgetattr(fd, &options);
    options.c_cflag = BAUD_RATE | CS8 | CLOCAL | CREAD;
    tcsetattr(fd, TCSANOW, &options);

    while (1) {
        memset(&data, 0, sizeof(data));
        data.x = cos(time(0)) * 10;
        data.y = sin(time(0)) * 10;
        data.z = 0;
        data.roll = 0;
        data.pitch = 0;
        data.yaw = 0;
        send_data(fd, data);
        usleep(100000);
    }

    close(fd);
    return 0;
}