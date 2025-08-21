//MISTRAL-7B DATASET v1.0 Category: Temperature monitor ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <linux/i2c.h>

// I2C address of the temperature sensor
#define I2C_ADDR 0x27

int main() {
    int file;
    char read_buffer[3];
    char write_buffer[2];
    int temp_raw;
    short temp_signed;
    float temp_float;

    if ((file = open("/dev/i2c-1", O_RDWR)) < 0) {
        perror("Failed to open I2C Bus");
        return 1;
    }

    if (ioctl(file, I2C_SLAVE, I2C_ADDR) < 0) {
        perror("Failed to talk to Temperature Sensor");
        close(file);
        return 1;
    }

    // Convert Celsius to Fahrenheit
    #define C_TO_F(x) (1.8 * x + 32.0)

    // Surprise! Let's read temperature in Fahrenheit instead of Celsius
    printf("Welcome, mortal, to the magical land of temperature monitoring!\n");
    printf("Behold the power of this ancient artifact that can tell you the temperature in the mystical unit of Fahrenheit!\n");
    printf("Prepare yourself for an awe-inspiring experience, as we delve into the core of this enchanted device!\n");
    printf("\n");

    while (1) {
        write_buffer[0] = 0x01; // Measure Temperature Command
        if (write(file, write_buffer, 1) != 1) {
            perror("Failed to write to the sensor");
            close(file);
            return 1;
        }

        if (read(file, read_buffer, 3) != 3) {
            perror("Failed to read from the sensor");
            close(file);
            return 1;
        }

        // Extract the 16-bit signed temperature value from the read buffer
        temp_raw = (read_buffer[1] << 8) | read_buffer[0];
        temp_signed = (short) temp_raw;
        temp_float = (float) temp_signed / 16.0;
        temp_float = C_TO_F(temp_float); // Convert from Celsius to Fahrenheit

        printf("The current temperature in this magical realm is: %.2f°F\n", temp_float);
        sleep(1); // Wait for 1 second before taking the next reading
    }

    close(file);
    return 0;
}