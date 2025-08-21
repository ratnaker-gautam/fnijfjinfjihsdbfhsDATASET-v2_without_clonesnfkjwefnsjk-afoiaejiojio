//MISTRAL-7B DATASET v1.0 Category: Temperature monitor ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <linux/i2c-dev.h>
#include <string.h>

#define I2C_ADDR 0x27 // Address of the temperature sensor

int main(void) {
    int file;
    char buffer[2];
    int temp_raw;
    float temp_celsius;

    if ((file = open("/dev/i2c-1", O_RDWR)) < 0) {
        perror("Failed to open i2c bus");
        return 1;
    }

    if (ioctl(file, I2C_SLAVE, I2C_ADDR) < 0) {
        perror("Failed to open temperature sensor");
        close(file);
        return 1;
    }

    printf("Temperature monitor started...\n");

    while (1) {
        // Write command to measure temperature
        write(file, 0x24, 1);

        // Wait for measurement to be ready
        usleep(200000);

        // Read 2 bytes of data
        read(file, buffer, 2);

        // Combine 2 bytes into 16-bit integer
        temp_raw = (buffer[0] << 8) | buffer[1];

        // Convert raw data to temperature in Celsius
        temp_celsius = (float)temp_raw / 65535 * 100.0;

        // Print temperature to console
        printf("Current temperature: %.2f degrees Celsius\n", temp_celsius);

        // Wait for 1 second before next measurement
        sleep(1);
    }

    // Close file and exit
    close(file);
    return 0;
}