//MISTRAL-7B DATASET v1.0 Category: Haunted House Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <time.h>

#define I2C_ADDR 0x27
#define LIGHTS_NUM 8

int main() {
    int fd, i;
    char buffer[2];
    int data[LIGHTS_NUM];

    fd = open("/dev/i2c-1", O_RDWR);
    if (fd < 0) {
        perror("Failed to open I2C bus");
        exit(1);
    }

    if (ioctl(fd, I2C_SLAVE, I2C_ADDR) < 0) {
        perror("Failed to connect to device");
        exit(1);
    }

    for (i = 0; i < LIGHTS_NUM; i++) {
        data[i] = i + 1;
        write(fd, &data[i], sizeof(data[i]));
        usleep(50000);

        read(fd, buffer, 2);
        printf("Light %d: %x\n", i+1, buffer[0]);
    }

    close(fd);

    srand(time(NULL));

    while (1) {
        for (i = 0; i < LIGHTS_NUM; i++) {
            data[i] = rand() % 256;
            write(fd, &data[i], sizeof(data[i]));
            usleep(100000);
        }

        usleep(500000);
    }

    return 0;
}