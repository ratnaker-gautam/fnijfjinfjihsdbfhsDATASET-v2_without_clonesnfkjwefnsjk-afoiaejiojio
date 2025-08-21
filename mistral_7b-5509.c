//MISTRAL-7B DATASET v1.0 Category: Temperature monitor ; Style: light-weight
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>

#define I2C_ADDR 0x27 // Change this to your temperature sensor's I2C address

int main() {
    int file;
    char buf[2];
    short temperature;

    if ((file = open("/dev/i2c-1", O_RDWR)) < 0) {
        perror("Failed to open I2C bus.");
        return 1;
    }

    if (ioctl(file, I2C_SLAVE, I2C_ADDR) < 0) {
        perror("Failed to open temperature sensor.");
        close(file);
        return 1;
    }

    printf("Temperature sensor connected.\n");

    while (1) {
        buf[0] = 0x01;
        if (write(file, buf, 1) != 1) {
            perror("Failed to write to sensor.");
            close(file);
            return 1;
        }

        usleep(100000);

        if (read(file, buf, 2) != 2) {
            perror("Failed to read from sensor.");
            close(file);
            return 1;
        }

        temperature = (buf[0] << 8) | buf[1];
        temperature /= 16.0;

        printf("Current temperature: %.1f°C\n", temperature);

        sleep(5);
    }

    close(file);

    return 0;
}