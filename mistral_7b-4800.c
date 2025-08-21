//MISTRAL-7B DATASET v1.0 Category: Temperature monitor ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <linux/i2c.h>

#define I2C_ADDR 0x27 //Change this according to your sensor address

struct i2c_data {
    int temp_raw;
    int temp_celsius;
};

int main(void) {
    int file;
    int error;
    char read_buf[2];
    char write_buf[2];
    struct i2c_data temp_data;

    if ((file = open("/dev/i2c-1", O_RDWR)) < 0) {
        perror("Can't open i2c device");
        return 1;
    }

    if (ioctl(file, I2C_SLAVE, I2C_ADDR) < 0) {
        perror("Can't talk to slave");
        return 1;
    }

    write_buf[0] = 0x94; //Read Temperature from sensor
    write_buf[1] = 0x00;

    if (write(file, write_buf, 2) != 2) {
        perror("Failed to write to slave");
        return 1;
    }

    read(file, read_buf, 2); //Read 2 bytes of data

    temp_data.temp_raw = (read_buf[1] << 8 | read_buf[0]) & 0xFFFC; //Remove sign bit
    temp_data.temp_celsius = (temp_data.temp_raw * 3500 / 65536) / 10; //Convert to Celsius

    printf("Temperature: %.1f degrees Celsius\n", temp_data.temp_celsius);

    close(file);
    return 0;
}