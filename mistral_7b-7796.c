//MISTRAL-7B DATASET v1.0 Category: Smart home automation ; Style: portable
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <linux/i2c-dev.h>
#include <stdlib.h>
#include <string.h>

#define I2C_ADDR 0x27 // Change this to your I2C address

int main(void) {
    int fd, ret;
    char buffer[2];
    char str[32];

    if ((fd = open("/dev/i2c-1", O_RDWR)) < 0) {
        perror("Failed to open i2c bus.");
        return 1;
    }

    if (ioctl(fd, I2C_SLAVE, I2C_ADDR) < 0) {
        perror("Failed to select the i2c address.");
        return 1;
    }

    printf("LED control using I2C\n");

    while (1) {
        buffer[0] = 0x01;
        ret = write(fd, buffer, 1);
        if (ret < 0) {
            perror("Failed to write to i2c.");
            return 1;
        }

        sleep(1);

        buffer[0] = 0x00;
        ret = write(fd, buffer, 1);
        if (ret < 0) {
            perror("Failed to write to i2c.");
            return 1;
        }

        sleep(1);
    }

    close(fd);
    return 0;
}