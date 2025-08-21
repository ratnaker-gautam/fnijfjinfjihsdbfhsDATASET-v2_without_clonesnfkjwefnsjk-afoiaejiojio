//MISTRAL-7B DATASET v1.0 Category: Temperature monitor ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <string.h>

#define I2C_ADDR 0x27

int main() {
    int file, ret;
    char buf[2];
    int temperature;

    if ((file = open("/dev/i2c-1", O_RDWR)) < 0) {
        perror("Failed to open i2c bus");
        return 1;
    }

    if (ioctl(file, I2C_SLAVE, I2C_ADDR) < 0) {
        perror("Failed to connect to i2c device");
        close(file);
        return 1;
    }

    while (1) {
        buf[0] = 0x1;
        ret = write(file, buf, 1);
        if (ret < 0) {
            perror("Failed to write to i2c device");
            close(file);
            return 1;
        }

        buf[0] = 0x0;
        ret = read(file, buf, 2);
        if (ret < 0) {
            perror("Failed to read from i2c device");
            close(file);
            return 1;
        }

        temperature = (buf[1] << 8 | buf[0]);
        temperature = temperature / 16;

        printf("Temperature: %d degrees Celsius\n", temperature);

        sleep(5);
    }

    close(file);
    return 0;
}