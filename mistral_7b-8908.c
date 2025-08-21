//MISTRAL-7B DATASET v1.0 Category: Fitness Tracker ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <linux/i2c.h>

// I2C Address of the Fitness Band
#define I2C_ADDR 0x3F

// Register Addresses
#define DEVICE_ID_REG 0x00
#define MEASUREMENT_REG 0x30
#define STATUS_REG 0x31
#define X_AXIS_DATA_REG 0x32
#define Y_AXIS_DATA_REG 0x33
#define Z_AXIS_DATA_REG 0x34
#define HEART_RATE_DATA_REG 0x35

int main() {
    int file;
    int x_axis, y_axis, z_axis, heart_rate;
    char buf[2];

    // Open I2C device file
    if ((file = open("/dev/i2c-1", O_RDWR)) < 0) {
        perror("Can't open i2c-1\n");
        exit(1);
    }

    // Attach the I2C bus to the device file
    if (ioctl(file, I2C_SLAVE, I2C_ADDR) < 0) {
        perror("Can't talk to i2c address:\n");
        exit(1);
    }

    // Initialize the fitness band
    write_byte(file, DEVICE_ID_REG, 0x01);

    // Main loop
    while (1) {
        // Read status register to check if new measurement is available
        read(file, buf, 1);
        if (buf[0] & 0x01) {
            // Read X, Y and Z axis data
            read(file, &x_axis, sizeof(x_axis));
            read(file, &y_axis, sizeof(y_axis));
            read(file, &z_axis, sizeof(z_axis));

            // Read heart rate data
            read(file, &buf, 2);
            heart_rate = (buf[0] << 8) | buf[1];

            // Print the data
            printf("X: %d, Y: %d, Z: %d, Heart Rate: %d\n", x_axis, y_axis, z_axis, heart_rate);

            // Clear status register to read new data
            write_byte(file, STATUS_REG, 0x01);

            // Sleep for 1 second
            usleep(1000000);
        }
    }

    // Close the device file
    close(file);

    return 0;
}

// Write a single byte to the I2C device
void write_byte(int file, char reg_addr, char data) {
    char buf[2];

    buf[0] = reg_addr;
    buf[1] = data;

    write(file, buf, 2);
}