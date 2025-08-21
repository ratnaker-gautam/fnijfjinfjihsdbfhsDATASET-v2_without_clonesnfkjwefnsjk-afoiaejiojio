//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>

/* I2C address of the TMP102 temperature sensor */
#define TMP102_I2C_ADDR 0x48

/* Temperature register address */
#define TMP102_REG_TEMP 0x00

/* Function to read the temperature from the TMP102 sensor */
float read_temperature(int fd)
{
    unsigned char data[2];

    /* Read the temperature register */
    if (read(fd, data, 2) != 2) {
        perror("Could not read temperature register");
        return -1;
    }

    /* Convert the data to a temperature value */
    int16_t raw_temp = (data[0] << 8) | data[1];
    float temp = raw_temp * 0.0625;

    return temp;
}

int main(void)
{
    int fd;
    float temp;

    /* Open the I2C device */
    fd = open("/dev/i2c-1", O_RDWR);
    if (fd < 0) {
        perror("Could not open I2C device");
        return EXIT_FAILURE;
    }

    /* Set the I2C slave address */
    if (ioctl(fd, I2C_SLAVE, TMP102_I2C_ADDR) < 0) {
        perror("Could not set I2C slave address");
        return EXIT_FAILURE;
    }

    /* Continuously read the temperature */
    while (1) {
        temp = read_temperature(fd);
        if (temp < 0) {
            perror("Could not read temperature");
            return EXIT_FAILURE;
        }

        /* Print the temperature to the console */
        printf("Temperature: %.2f C\n", temp);

        /* Sleep for 1 second */
        sleep(1);
    }

    /* Close the I2C device */
    close(fd);

    return EXIT_SUCCESS;
}