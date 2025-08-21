//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <linux/types.h>
#include <linux/i2c-dev.h>

#define I2C_SLAVE 0x0703
#define I2C_FUNCTION_I2C 0
#define I2C_BUS_SMBUS 0x00
#define I2C_SMBUS_READ 0
#define I2C_SMBUS_BYTE 0
#define I2C_SMBUS_WORD_DATA 0x00
#define I2C_SMBUS_BLOCK_MAX 32
#define I2C_SMBUS_BLOCK_DATA 0x00
#define I2C_SMBUS_I2C_BLOCK_MAX 32
#define I2C_SMBUS_I2C_BLOCK_DATA 0x00

#define TEMP_REGISTER 0x05
#define TEMP_SHIFT 4
#define TEMP_MULTIPLIER 625
#define TEMP_OFFSET -5000

int file;
char *filename = "/dev/i2c-1";

int main() {
    int addr = 0x48;
    int result;
    unsigned char config[2] = {0x00, 0x00};
    unsigned char data[2] = {0x00, 0x00};

    file = open(filename, O_RDWR);

    if (file < 0) {
        printf("Failed to open the bus.\n");
        exit(1);
    }

    if (ioctl(file, I2C_SLAVE, addr) < 0) {
        printf("Failed to acquire bus access and/or talk to slave.\n");
        exit(1);
    }

    if (ioctl(file, I2C_RDWR, config) < 0) {
        printf("Failed to send config byte.\n");
        exit(1);
    }

    if (ioctl(file, I2C_RDWR, data) < 0) {
        printf("Failed to read data byte.\n");
        exit(1);
    }

    close(file);

    printf("Temperature: %d\n", (data[0] >> TEMP_SHIFT) * TEMP_MULTIPLIER + TEMP_OFFSET);

    return 0;
}