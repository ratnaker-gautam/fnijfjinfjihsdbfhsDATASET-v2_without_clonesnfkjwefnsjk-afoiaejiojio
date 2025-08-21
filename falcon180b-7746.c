//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <sys/time.h>
#include <math.h>

#define PI 3.14159265358979323846

// Function to convert degrees to radians
double deg_to_rad(double deg) {
    return deg * PI / 180.0;
}

int main() {
    int fd;
    struct termios options;

    // Open the serial port
    fd = open("/dev/ttyUSB0", O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        perror("Error: Unable to open serial port");
        exit(1);
    }

    // Configure the serial port options
    tcgetattr(fd, &options);
    cfsetispeed(&options, B9600);
    cfsetospeed(&options, B9600);
    options.c_cflag |= (CREAD | CLOCAL);
    options.c_cflag &= ~(PARENB | CSTOPB | CSIZE);
    options.c_lflag = 0;
    tcsetattr(fd, TCSANOW, &options);

    // Initialize the drone position
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;
    double vx = 0.0;
    double vy = 0.0;
    double vz = 0.0;

    // Main loop
    while (1) {
        // Read the current position
        char buf[64];
        read(fd, buf, sizeof(buf));

        // Parse the position data
        double roll, pitch, yaw, alt, vel_x, vel_y, vel_z;
        sscanf(buf, "AT*GPS=%f,%f,%f,%f,%f,%f,%f\r\n", &roll, &pitch, &yaw, &alt, &vel_x, &vel_y, &vel_z);

        // Update the drone position
        x += cos(deg_to_rad(yaw)) * vel_x * 0.1;
        y += sin(deg_to_rad(yaw)) * vel_x * 0.1;
        z += vel_z * 0.1;

        // Send a command to move the drone
        char cmd[64];
        sprintf(cmd, "AT*RC=%d,%d,%d\r\n", 1500, 1500, 1500);
        write(fd, cmd, strlen(cmd));

        // Wait for 10ms
        usleep(10000);
    }

    close(fd);
    return 0;
}