//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <linux/i2c.h>

#define I2C_BUS "/dev/i2c-1"

int main(int argc, char **argv)
{
    int fd;
    struct i2c_msg msgs[2];
    struct i2c_rdwr_ioctl_data ioctl_data;
    uint8_t reg_addr = 0x00;
    uint8_t buf[2];
    float temp;
    int ret;

    // Open I2C bus
    if ((fd = open(I2C_BUS, O_RDWR)) < 0) {
        perror("open");
        return EXIT_FAILURE;
    }

    // Set I2C slave address
    if (ioctl(fd, I2C_SLAVE, 0x48) < 0) {
        perror("ioctl");
        close(fd);
        return EXIT_FAILURE;
    }

    // Read temperature register
    msgs[0].addr = 0x48;
    msgs[0].flags = 0;
    msgs[0].len = 1;
    msgs[0].buf = &reg_addr;

    msgs[1].addr = 0x48;
    msgs[1].flags = I2C_M_RD;
    msgs[1].len = 2;
    msgs[1].buf = buf;

    ioctl_data.msgs = msgs;
    ioctl_data.nmsgs = 2;

    if ((ret = ioctl(fd, I2C_RDWR, &ioctl_data)) < 0) {
        perror("ioctl");
        close(fd);
        return EXIT_FAILURE;
    }

    // Convert temperature to Celsius
    temp = (float)((int16_t)((buf[0] << 8) | buf[1]) >> 4) / 16.0;

    // Print temperature
    printf("Temperature: %.2f C\n", temp);

    // Close I2C bus
    close(fd);

    return EXIT_SUCCESS;
}