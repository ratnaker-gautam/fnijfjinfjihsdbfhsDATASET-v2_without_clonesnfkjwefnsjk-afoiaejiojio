//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <math.h>

#define I2C_SLAVE "0x48"
#define TEMP_REGISTER 0x00
#define PWR_REGISTER 0x06
#define CONFIG_REGISTER 0x07

int main() {
    int file;
    int result;
    unsigned char buf[10];

    // Open the I2C bus
    file = open("/dev/i2c-1", O_RDWR);
    if (file < 0) {
        printf("Failed to open the I2C bus.\n");
        exit(1);
    }

    // Set the I2C slave address
    result = ioctl(file, I2C_SLAVE, I2C_SLAVE);
    if (result < 0) {
        printf("Failed to set the I2C slave address.\n");
        exit(1);
    }

    // Read the temperature register
    buf[0] = TEMP_REGISTER;
    result = write(file, buf, 1);
    if (result!= 1) {
        printf("Failed to write to the temperature register.\n");
        exit(1);
    }

    usleep(10000); // Wait for the temperature conversion to complete

    result = read(file, buf, 2);
    if (result!= 2) {
        printf("Failed to read from the temperature register.\n");
        exit(1);
    }

    // Convert the temperature data to Celsius
    int temp = (buf[0] << 8) | buf[1];
    float celsius = (temp - 256) / 16.0;

    // Print the temperature in Celsius
    printf("Temperature: %.2f°C\n", celsius);

    // Close the I2C bus
    close(file);

    return 0;
}