//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>

#define I2C_SLAVE 0x0703
#define I2C_FUNCTION_SMBUS_BYTE 0x00
#define I2C_FUNCTION_SMBUS_BYTE_DATA 0x40
#define I2C_FUNCTION_SMBUS_WORD_DATA 0x42

int main() {
    int file, result;
    char *dev_name = "/dev/i2c-1";
    unsigned char buf[2] = {0x00, 0x00};

    file = open(dev_name, O_RDWR);
    if (file < 0) {
        printf("Failed to open the bus.\n");
        exit(1);
    }

    if (ioctl(file, I2C_SLAVE, 0x08) < 0) {
        printf("Failed to acquire bus access and/or talk to slave.\n");
        exit(1);
    }

    buf[0] = 0x01; // turn on light 1
    result = write(file, buf, 2);
    if (result!= 2) {
        printf("Failed to write to the bus.\n");
        exit(1);
    }

    buf[0] = 0x02; // turn off light 2
    result = write(file, buf, 2);
    if (result!= 2) {
        printf("Failed to write to the bus.\n");
        exit(1);
    }

    buf[0] = 0x03; // turn on light 3
    result = write(file, buf, 2);
    if (result!= 2) {
        printf("Failed to write to the bus.\n");
        exit(1);
    }

    close(file);
    return 0;
}