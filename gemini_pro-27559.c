//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c.h>
#include <linux/i2c-dev.h>

#define DS1621_ADDR 0x4F

int main(void)
{
    int fd;
    char devname[20];
    int16_t raw_temp;
    float temp;

    // Open the I2C device
    snprintf(devname, sizeof(devname), "/dev/i2c-%d", 1);
    fd = open(devname, O_RDWR);
    if (fd < 0) {
        perror("Could not open I2C device");
        return 1;
    }

    // Connect to the DS1621 temperature sensor
    if (ioctl(fd, I2C_SLAVE, DS1621_ADDR) < 0) {
        perror("Could not connect to DS1621");
        close(fd);
        return 1;
    }

    // Read the temperature data
    if (read(fd, &raw_temp, 2) < 2) {
        perror("Could not read temperature data");
        close(fd);
        return 1;
    }

    // Convert the raw temperature data to a temperature in degrees Celsius
    temp = (raw_temp >> 8) + 0.0625 * (raw_temp & 0xFF);

    // Print the temperature
    printf("Temperature: %.2f°C\n", temp);

    // Close the I2C device
    close(fd);

    return 0;
}