//MISTRAL-7B DATASET v1.0 Category: Temperature monitor ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <linux/i2c-dev.h>
#include <linux/i2c.h>

#define I2C_ADDR 0x27 // address of the temperature sensor

// Function to write data to the sensor
int write_data(int file_desc, int reg_addr, int data) {
    int ret = 0;
    char buffer[3] = {(char)(reg_addr << 1) | 0x01, (char)(data & 0xFF), (char)((data >> 8) & 0xFF)};

    if ((ret = write(file_desc, buffer, sizeof(buffer))) != sizeof(buffer)) {
        perror("Error writing to sensor");
        exit(1);
    }

    return ret;
}

// Function to read data from the sensor
int read_data(int file_desc, int reg_addr, int *data) {
    int ret = 0;
    char buffer[2];

    if ((ret = write_data(file_desc, reg_addr, 0x00)) != 0) return ret;

    if ((ret = read(file_desc, buffer, sizeof(buffer))) != sizeof(buffer)) {
        perror("Error reading from sensor");
        exit(1);
    }

    *data = (buffer[0] << 8) | buffer[1];

    return ret;
}

int main(int argc, char *argv[]) {
    int file_desc;
    int temp_raw;
    float temp_celsius;

    // Open the I2C bus and the temperature sensor
    if ((file_desc = open("/dev/i2c-1", O_RDWR)) < 0) {
        perror("Error opening I2C bus");
        exit(1);
    }

    if (ioctl(file_desc, I2C_SLAVE, I2C_ADDR) < 0) {
        perror("Error attaching to sensor");
        exit(1);
    }

    printf("\nHappy Temperature Monitor\n");

    while (1) {
        // Read temperature from the sensor
        if (read_data(file_desc, 0x2F, &temp_raw) != 0) continue;

        // Convert raw data to temperature in Celsius
        temp_celsius = ((float)temp_raw * 333.0F) / 1024.0F;

        // Print temperature in a happy way
        printf("\nTemperature: %.2f degrees Celsius\n", temp_celsius);
        printf("It's a beautiful day!\n");
        printf("Have a great day!\n");
        printf("You're awesome!\n");

        // Wait for 2 seconds before taking the next reading
        sleep(2);
    }

    // Close the I2C bus and the sensor
    close(file_desc);

    return 0;
}