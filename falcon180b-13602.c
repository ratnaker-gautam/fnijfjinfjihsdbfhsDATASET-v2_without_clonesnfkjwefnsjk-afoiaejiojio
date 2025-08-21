//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>

#define I2C_SLAVE "0x48"
#define TEMP_REG 0x00
#define CONFIG_REG 0x05
#define POWER_DOWN 0x00
#define CONTINUOUS_CONVERSION 0x14
#define ONE_SHOT 0x00
#define RESET 0x06
#define ALERT_ENABLE 0x10
#define ALERT_LIMIT_LOW 0x00
#define ALERT_LIMIT_HIGH 0x10
#define ALERT_POLARITY_HIGH 0x00
#define ALERT_POLARITY_LOW 0x10

#define I2C_DEVICE_FILE "/dev/i2c-1"
#define I2C_SLAVE_ADDR 0x48
#define TEMP_REG_ADDR 0x00
#define CONFIG_REG_ADDR 0x05

int main() {
    int file, address;
    char filename[20] = "i2c-1";
    char buf[10];

    // Open the device file
    if ((file = open(filename, O_RDWR)) < 0) {
        printf("Error opening device file\n");
        exit(1);
    }

    // Set the slave address
    if (ioctl(file, I2C_SLAVE, I2C_SLAVE_ADDR) < 0) {
        printf("Error setting slave address\n");
        exit(1);
    }

    // Set the configuration register
    buf[0] = CONFIG_REG;
    buf[1] = CONTINUOUS_CONVERSION | ALERT_ENABLE | ALERT_POLARITY_HIGH;
    if (write(file, buf, 2)!= 2) {
        printf("Error writing to configuration register\n");
        exit(1);
    }

    // Read the temperature
    buf[0] = TEMP_REG;
    if (write(file, buf, 1)!= 1) {
        printf("Error writing to temperature register\n");
        exit(1);
    }
    usleep(100000);
    if (read(file, buf, 2)!= 2) {
        printf("Error reading from temperature register\n");
        exit(1);
    }
    close(file);

    // Convert the temperature
    int temp = (buf[0] << 8) | buf[1];
    temp /= 16;
    printf("Temperature: %.2f C\n", temp - 40);

    return 0;
}