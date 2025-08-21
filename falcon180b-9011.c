//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>
#include <math.h>

#define PI 3.14159265358979323846
#define G 9.81

int main() {
    int fd;
    struct termios settings;
    char buffer[1024];
    int nbytes;
    double roll, pitch, yaw, thrust;
    double vx, vy, vz, ax, ay, az;
    double omega_x, omega_y, omega_z;
    double t = 0;
    double dt = 0.01;

    fd = open("/dev/ttyUSB0", O_RDWR | O_NOCTTY);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    tcgetattr(fd, &settings);
    cfsetispeed(&settings, B9600);
    cfsetospeed(&settings, B9600);
    tcsetattr(fd, TCSANOW, &settings);

    while (1) {
        memset(buffer, 0, sizeof(buffer));
        nbytes = read(fd, buffer, sizeof(buffer));
        if (nbytes > 0) {
            printf("Received: %s\n", buffer);
        }

        roll = atof(strtok(buffer, ","));
        pitch = atof(strtok(NULL, ","));
        yaw = atof(strtok(NULL, ","));
        thrust = atof(strtok(NULL, ","));

        vx = cos(yaw) * cos(pitch) * thrust;
        vy = sin(yaw) * cos(pitch) * thrust;
        vz = sin(pitch) * thrust;

        ax = -vx;
        ay = -vy;
        az = -vz - G;

        omega_x = -vy * roll + vx * ay;
        omega_y = vx * roll + vy * ay;
        omega_z = vz * roll - G * sin(pitch);

        vx += omega_x * dt;
        vy += omega_y * dt;
        vz += omega_z * dt;

        ax += omega_x * dt;
        ay += omega_y * dt;
        az += omega_z * dt;

        printf("Time: %f\n", t);
        printf("Position: (%f, %f, %f)\n", vx, vy, vz);
        printf("Velocity: (%f, %f, %f)\n", ax, ay, az);
        printf("Attitude: (%f, %f, %f)\n", roll, pitch, yaw);
        printf("Thrust: %f\n", thrust);
        printf("\n");

        t += dt;
    }

    close(fd);
    return 0;
}