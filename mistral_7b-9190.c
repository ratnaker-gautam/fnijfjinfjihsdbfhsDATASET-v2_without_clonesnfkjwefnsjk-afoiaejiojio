//MISTRAL-7B DATASET v1.0 Category: Fitness Tracker ; Style: Cryptic
#define _CRYPTIC_FITNESS_TRACKER_
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <linux/i2c-dev.h>
#include <math.h>

#define I2C_ADDR 0x23
#define REG_ADDR_X_AXIS 0x32
#define REG_ADDR_Y_AXIS 0x34
#define REG_ADDR_Z_AXIS 0x36

typedef struct {
    int x;
    int y;
    int z;
} Axis;

Axis read_axis_values() {
    int file;
    char buf[2];
    int x_axis, y_axis, z_axis;

    if ((file = open("/dev/i2c-1", O_RDWR)) < 0) {
        perror("Failed to open i2c bus");
        exit(1);
    }

    if (ioctl(file, I2C_SLAVE, I2C_ADDR) < 0) {
        perror("Failed to connect to i2c slave");
        exit(1);
    }

    Axis axis;

    buf[0] = REG_ADDR_X_AXIS;
    write(file, buf, 1);

    read(file, buf, 2);
    x_axis = buf[1] << 8 | buf[0];

    buf[0] = REG_ADDR_Y_AXIS;
    write(file, buf, 1);

    read(file, buf, 2);
    y_axis = buf[1] << 8 | buf[0];

    buf[0] = REG_ADDR_Z_AXIS;
    write(file, buf, 1);

    read(file, buf, 2);
    z_axis = buf[1] << 8 | buf[0];

    axis.x = x_axis;
    axis.y = y_axis;
    axis.z = z_axis;

    close(file);

    return axis;
}

int main(int argc, char *argv[]) {
    int steps = 0;
    Axis current_axis, prev_axis;

    while (1) {
        current_axis = read_axis_values();

        if (prev_axis.x == 0 && current_axis.x != 0) {
            steps++;
        }

        prev_axis = current_axis;

        printf("Axis X: %d\n", current_axis.x);
        printf("Axis Y: %d\n", current_axis.y);
        printf("Axis Z: %d\n", current_axis.z);
        printf("Steps: %d\n", steps);

        usleep(100000);
    }

    return 0;
}