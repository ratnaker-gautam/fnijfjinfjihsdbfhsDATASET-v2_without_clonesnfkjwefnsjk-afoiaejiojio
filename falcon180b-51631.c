//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>

#define BAUDRATE B115200
#define DEVICE "/dev/ttyUSB0"

int main() {
    int fd;
    struct termios options;

    fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        printf("Error opening %s\n", DEVICE);
        exit(1);
    }

    tcgetattr(fd, &options);

    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    options.c_cflag |= CREAD | CLOCAL;
    options.c_cflag &= ~(CSIZE | PARENB);

    tcsetattr(fd, TCSANOW, &options);

    while (1) {
        char buf[1024];
        int nbytes;
        double pitch, roll, yaw, thrust;

        nbytes = read(fd, buf, sizeof(buf));
        if (nbytes <= 0) {
            printf("Error reading from %s\n", DEVICE);
            break;
        }

        sscanf(buf, "PITCH: %lf\nROLL: %lf\nYAW: %lf\nTHRUST: %lf\n", &pitch, &roll, &yaw, &thrust);

        printf("Pitch: %.2f\nRoll: %.2f\nYaw: %.2f\nThrust: %.2f\n", pitch, roll, yaw, thrust);
    }

    close(fd);
    return 0;
}