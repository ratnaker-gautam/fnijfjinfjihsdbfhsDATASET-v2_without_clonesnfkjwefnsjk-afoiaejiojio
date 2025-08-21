//MISTRAL-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <linux/i2c.h>

#define I2C_ADDR 0x68

struct rc_data {
    int x;
    int y;
    int button_a;
    int button_b;
};

int main() {
    int file;
    char buf[2];
    int addr = I2C_ADDR;
    struct i2c_rdwr_ioctl_data i2c_data;
    struct i2c_msg msgs[2];
    struct rc_data rc_data;

    if ((file = open("/dev/i2c-1", O_RDWR)) < 0) {
        perror("Failed to open i2c bus\n");
        return 1;
    }

    if (ioctl(file, I2C_RDWR, (void *)&addr) < 0) {
        perror("Failed to set I2C slave address\n");
        return 1;
    }

    msgs[0].addr = addr;
    msgs[0].flags = 0;
    msgs[0].len = 2;
    msgs[0].buf = buf;

    msgs[1].addr = addr;
    msgs[1].flags = I2C_M_RD;
    msgs[1].len = sizeof(rc_data);
    msgs[1].buf = (char *)&rc_data;

    i2c_data.msgs = msgs;
    i2c_data.nmsgs = 2;

    if (ioctl(file, I2C_RDWR, (void *)&i2c_data) < 0) {
        perror("Failed to read data from RC\n");
        return 1;
    }

    printf("X axis : %d\n", rc_data.x);
    printf("Y axis : %d\n", rc_data.y);
    printf("Button A: %d\n", rc_data.button_a);
    printf("Button B: %d\n", rc_data.button_b);

    if (rc_data.x > 100) {
        printf("Forward\n");
        write(file, &rc_data, sizeof(rc_data));
        usleep(100000);
        write(file, &rc_data, sizeof(rc_data));
        usleep(100000);
        write(file, &rc_data, sizeof(rc_data));
    } else if (rc_data.x < -100) {
        printf("Backward\n");
        write(file, &rc_data, sizeof(rc_data));
        usleep(100000);
        write(file, &rc_data, sizeof(rc_data));
        usleep(100000);
        write(file, &rc_data, sizeof(rc_data));
    }

    if (rc_data.y > 100) {
        printf("Right\n");
        write(file, &rc_data, sizeof(rc_data));
        usleep(100000);
        write(file, &rc_data, sizeof(rc_data));
        usleep(100000);
        write(file, &rc_data, sizeof(rc_data));
    } else if (rc_data.y < -100) {
        printf("Left\n");
        write(file, &rc_data, sizeof(rc_data));
        usleep(100000);
        write(file, &rc_data, sizeof(rc_data));
        usleep(100000);
        write(file, &rc_data, sizeof(rc_data));
    }

    if (rc_data.button_a) {
        printf("Button A pressed\n");
        write(file, &rc_data, sizeof(rc_data));
    }

    if (rc_data.button_b) {
        printf("Button B pressed\n");
        write(file, &rc_data, sizeof(rc_data));
    }

    close(file);

    return 0;
}