//MISTRAL-7B DATASET v1.0 Category: Temperature monitor ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>

#define I2C_ADDR 0x27 // Change this to the address of your temperature sensor

int main(void) {
    int file;
    int data;

    if ((file = open("/dev/i2c-1", O_RDWR)) < 0) {
        perror("Couldn't open i2c device");
        exit(1);
    }

    if (ioctl(file, I2C_SLAVE, I2C_ADDR) < 0) {
        perror("Couldn't talk to the sensor");
        close(file);
        exit(1);
    }

    printf("\nTemperature Monitor v1.0\n");
    printf("-------------------------\n");

    while (1) {
        data = 0;
        if (ioctl(file, I2C_RDWR, 0x24) < 0) {
            perror("Error reading temperature");
            close(file);
            exit(1);
        }
        if (ioctl(file, I2C_RDWR, 0xBE) < 0) {
            perror("Error reading temperature");
            close(file);
            exit(1);
        }
        read(file, &data, 2);
        close(file);

        // Convert raw data to temperature value in Celsius
        int temperature = (data << 8 | read(file, &data, 1)) >> 4;
        temperature *= 0.0625;

        printf("\nCurrent Temperature: %.2f degrees Celsius\n", temperature);
        sleep(1); // Wait for 1 second before taking next reading
    }

    close(file);
    return 0;
}