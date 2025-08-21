//MISTRAL-7B DATASET v1.0 Category: Drone Remote Control ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <string.h>
#include <time.h>

#define I2C_ADDR 0x40 // Drone I2C address

struct i2c_data {
    int x;
    int y;
    int z;
    int w;
    int v;
};

void i2c_write(int fd, int reg, int value) {
    char buf[2];
    buf[0] = (reg << 1) | 0x01;
    buf[1] = value;
    write(fd, buf, 2);
}

void i2c_read(int fd, int reg, int *value) {
    char buf[2];
    write(fd, &reg, 1);
    read(fd, buf, 2);
    *value = buf[1];
}

void send_data(int fd, struct i2c_data data) {
    char buf[10];
    int16_t x, y, z, w, v;

    x = data.x;
    y = data.y;
    z = data.z;
    w = data.w;
    v = data.v;

    x = htons(x);
    y = htons(y);
    z = htons(z);
    w = htons(w);
    v = htons(v);

    buf[0] = 0x01; // Start
    buf[1] = 0x05; // Number of data bytes

    buf[2] = (x >> 8) & 0xFF;
    buf[3] = x & 0xFF;
    buf[4] = (y >> 8) & 0xFF;
    buf[5] = y & 0xFF;
    buf[6] = (z >> 8) & 0xFF;
    buf[7] = z & 0xFF;
    buf[8] = (w >> 8) & 0xFF;
    buf[9] = w & 0xFF;
    buf[10] = (v >> 8) & 0xFF;
    buf[11] = v & 0xFF;

    write(fd, buf, 12);
}

int main() {
    int fd;
    struct i2c_data data;

    fd = open("/dev/i2c-1", O_RDWR);
    if (fd < 0) {
        perror("Failed to open I2C device");
        exit(1);
    }

    if (ioctl(fd, I2C_SLAVE, I2C_ADDR) < 0) {
        perror("Failed to select device");
        exit(1);
    }

    printf("Connected to drone\n");

    while (1) {
        data.x = rand() % 100 - 50;
        data.y = rand() % 100 - 50;
        data.z = rand() % 100 - 50;
        data.w = rand() % 30 - 15;
        data.v = rand() % 5 + 5;

        send_data(fd, data);
        usleep(100000); // Wait 100ms before sending next data
    }

    close(fd);

    printf("Program ended\n");

    return 0;
}