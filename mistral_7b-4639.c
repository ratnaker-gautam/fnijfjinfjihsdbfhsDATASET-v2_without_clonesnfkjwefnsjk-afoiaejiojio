//MISTRAL-7B DATASET v1.0 Category: Temperature monitor ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>

#define I2C_ADDR 0x27 // DS18B20 temperature sensor I2C address

void i2c_write_byte(int file, unsigned char data) {
    write(file, &data, 1);
    usleep(40);
}

void i2c_write_byte_data(int file, unsigned char reg, unsigned char data) {
    i2c_write_byte(file, (reg << 1) | 0x01);
    i2c_write_byte(file, data);
}

int i2c_read_byte(int file) {
    char data;
    read(file, &data, 1);
    return data;
}

int i2c_read_byte_data(int file, unsigned char reg) {
    i2c_write_byte_data(file, reg, 0x00);
    return i2c_read_byte(file);
}

int main() {
    int file;
    unsigned char data[2];
    float temperature_celsius, temperature_fahrenheit;

    if ((file = open("/dev/i2c-1", O_RDWR)) < 0) {
        perror("Failed to open i2c bus.");
        exit(1);
    }

    if (ioctl(file, I2C_SLAVE, I2C_ADDR) < 0) {
        perror("Failed to select temperature sensor.");
        exit(1);
    }

    i2c_write_byte_data(file, 0x24, 0x61); // Configure temperature sensor

    while (1) {
        data[0] = i2c_read_byte_data(file, 0x92); // Read temperature low byte
        data[1] = i2c_read_byte_data(file, 0x93); // Read temperature high byte

        temperature_celsius = (data[1] << 8 | data[0]) * 0.0625;
        temperature_fahrenheit = temperature_celsius * 1.8 + 32.0;

        printf("\nTemperature in degrees Celsius: %.2f\n", temperature_celsius);
        printf("Temperature in degrees Fahrenheit: %.2f\n", temperature_fahrenheit);

        sleep(1);
    }

    close(file);
    return 0;
}