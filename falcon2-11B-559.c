//Falcon2-11B DATASET v1.0 Category: Smart home light control ; Style: introspective
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <stdlib.h>
#include <linux/i2c-dev.h>

#define I2C_DEV_NAME "/dev/i2c-1"
#define LIGHT_ADDR 0x48
#define LED_MASK 0x01

void set_light_color(int red, int green, int blue) {
    int fd = open(I2C_DEV_NAME, O_RDWR);
    if (fd < 0) {
        perror("Error opening I2C device");
        exit(1);
    }

    if (ioctl(fd, I2C_SLAVE, LIGHT_ADDR) < 0) {
        perror("Error setting I2C slave");
        exit(1);
    }

    if (write(fd, &red, sizeof(int))!= sizeof(int)) {
        perror("Error writing to I2C device");
        exit(1);
    }

    if (write(fd, &green, sizeof(int))!= sizeof(int)) {
        perror("Error writing to I2C device");
        exit(1);
    }

    if (write(fd, &blue, sizeof(int))!= sizeof(int)) {
        perror("Error writing to I2C device");
        exit(1);
    }

    close(fd);
}

int main() {
    set_light_color(255, 0, 0); // Red
    set_light_color(0, 255, 0); // Green
    set_light_color(0, 0, 255); // Blue

    return 0;
}