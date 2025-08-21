//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <linux/i2c-dev.h>

#define I2C_SLAVE "0x48" // Change this to your device's address
#define I2C_BUS "/dev/i2c-1" // Change this to your device's bus
#define REG_TEMP 0x05
#define REG_CONFIG 0x01
#define REG_TH 0x06
#define REG_TL 0x07
#define REG_CONFIG_OS (1 << 1)

int i2c_smbus_read_word_data(int file, unsigned char command);
int i2c_smbus_write_word_data(int file, unsigned char command, unsigned short value);

int main(int argc, char **argv) {
    int file, ret;
    unsigned char config;
    unsigned short temp;
    int temp_c;

    file = open(I2C_BUS, O_RDWR);
    if (file < 0) {
        printf("Failed to open the bus.\n");
        return 1;
    }

    if (ioctl(file, I2C_SLAVE, I2C_SLAVE) < 0) {
        printf("Failed to acquire bus access and/or talk to slave.\n");
        return 1;
    }

    ret = i2c_smbus_read_word_data(file, REG_CONFIG);
    if (ret < 0) {
        printf("Failed to read config register.\n");
        return 1;
    }
    config = ret;

    if ((config & REG_CONFIG_OS) == 0) {
        i2c_smbus_write_word_data(file, REG_CONFIG, config | REG_CONFIG_OS);
    }

    while (1) {
        ret = i2c_smbus_read_word_data(file, REG_TEMP);
        if (ret < 0) {
            printf("Failed to read temperature register.\n");
            break;
        }
        temp = ret;

        temp_c = (temp * 100) / 256 - 50;

        printf("Temperature: %.2f C\n", temp_c);
        usleep(100000); // Wait for 100ms before reading again
    }

    close(file);
    return 0;
}

int i2c_smbus_read_word_data(int file, unsigned char command) {
    int ret;
    unsigned char data[2];

    data[0] = command;
    ret = ioctl(file, I2C_SMBUS, data);
    if (ret < 0) {
        printf("Error reading data.\n");
        return ret;
    }

    return (data[0] << 8) | data[1];
}

int i2c_smbus_write_word_data(int file, unsigned char command, unsigned short value) {
    int ret;
    unsigned char data[3];

    data[0] = command;
    data[1] = (value >> 8) & 0xFF;
    data[2] = value & 0xFF;

    ret = ioctl(file, I2C_SMBUS, data);
    if (ret < 0) {
        printf("Error writing data.\n");
        return ret;
    }

    return 0;
}