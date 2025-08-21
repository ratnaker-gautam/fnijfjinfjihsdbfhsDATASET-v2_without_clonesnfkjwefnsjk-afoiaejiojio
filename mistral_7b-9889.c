//MISTRAL-7B DATASET v1.0 Category: Temperature monitor ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>

#define I2C_ADDR 0x27 // Address of the temperature sensor

int main() {
    int file;
    char buffer[2];
    short temperature;

    if ((file = open("/dev/i2c-1", O_RDWR)) < 0) {
        perror("Couldn't open i2c device");
        exit(1);
    }

    if (ioctl(file, I2C_SLAVE, I2C_ADDR) < 0) {
        perror("Couldn't open sensor at address 0x27");
        exit(1);
    }

    printf("Temperature Monitor Program\n");
    printf("=============================\n");
    printf("Reading temperature from sensor...\n");

    while (1) {
        buffer[0] = 0x01; // Command for temperature reading
        if (write(file, buffer, 1) != 1) {
            perror("Couldn't write to sensor");
            exit(1);
        }

        if (read(file, buffer, 2) != 2) {
            perror("Couldn't read from sensor");
            exit(1);
        }

        // Combine two bytes into a short integer
        temperature = buffer[0] << 8 | buffer[1];

        printf("Temperature: %.1f degrees Celsius\n", temperature / 10.0);

        sleep(1); // Wait for 1 second before reading again
    }

    close(file);
    return 0;
}