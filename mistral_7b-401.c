//MISTRAL-7B DATASET v1.0 Category: Temperature monitor ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>

// Our I2C device address may vary based on the sensor used.
#define I2C_ADDR 0x27

// Function to write data to I2C device
int write_data(int file, char *buf, int len) {
    int ret = write(file, buf, len);
    if (ret < 0) {
        perror("Write error:");
        exit(EXIT_FAILURE);
    }
    return ret;
}

// Function to read data from I2C device
int read_data(int file, char *buf, int len) {
    int ret = read(file, buf, len);
    if (ret < 0) {
        perror("Read error:");
        exit(EXIT_FAILURE);
    }
    return ret;
}

// Function to initialize I2C device
int init_i2c(void) {
    int file;

    if ((file = open("/dev/i2c-1", O_RDWR)) < 0) {
        perror("Can't open i2c-1\n");
        exit(EXIT_FAILURE);
    }

    if (ioctl(file, I2C_SLAVE, I2C_ADDR) < 0) {
        perror("Can't talk to slave:\n");
        exit(EXIT_FAILURE);
    }

    return file;
}

// Function to read temperature from sensor
float read_temp(int file) {
    char buf[2];
    int addr = 0x92; // register address for temperature measurement

    write_data(file, &addr, 1);
    usleep(100000); // wait for conversion to complete

    read_data(file, buf, 2);

    // MSB first
    return ((buf[0] << 8) | buf[1]) / 10.0;
}

int main() {
    int file;
    float temp;

    // Initialize I2C device
    file = init_i2c();

    // Loop to read temperature and print every second
    while (1) {
        temp = read_temp(file);
        printf("\nTemperature: %.1f°C", temp);
        sleep(1);
    }

    // Close I2C device
    close(file);

    return 0;
}