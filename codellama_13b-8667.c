//Code Llama-13B DATASET v1.0 Category: Temperature monitor ; Style: careful
/*
 * Temperature monitor program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <linux/i2c-dev.h>
#include <linux/i2c.h>

#define I2C_DEVICE "/dev/i2c-1"
#define I2C_ADDR 0x18
#define I2C_REG 0x00

int main() {
    int fd, ret, i;
    char buf[8];

    if ((fd = open(I2C_DEVICE, O_RDWR)) < 0) {
        perror("Unable to open i2c device");
        return -1;
    }

    if (ioctl(fd, I2C_SLAVE, I2C_ADDR) < 0) {
        perror("Unable to select i2c device");
        close(fd);
        return -1;
    }

    while (1) {
        // read temperature
        if ((ret = read(fd, buf, 8)) < 0) {
            perror("Unable to read from i2c device");
            close(fd);
            return -1;
        }

        // print temperature
        printf("Temperature: %d C\n", (buf[0] << 8) | buf[1]);

        // sleep for 1 second
        sleep(1);
    }

    close(fd);
    return 0;
}