//MISTRAL-7B DATASET v1.0 Category: Temperature monitor ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <linux/i2c.h>

#define I2C_ADDR 0x1A

int main()
{
    int file;
    int err;
    char buf[2];
    int temp;

    if((file = open("/dev/i2c-1", O_RDWR)) < 0) {
        perror("Failed to open the i2c bus\n");
        return 1;
    }

    if(ioctl(file, I2C_SLAVE, I2C_ADDR) < 0) {
        perror("Failed to talk to the sensor\n");
        return 1;
    }

    while(1) {
        buf[0] = 0x01;
        write(file, buf, 1);
        usleep(200000);

        buf[0] = 0x00;
        buf[1] = 0x00;
        write(file, buf, 2);

        err = read(file, buf, 2);
        if(err < 0) {
            perror("Failed to read from sensor\n");
            return 1;
        }

        temp = (buf[1] << 8 | buf[0]) & 0xFFF;
        temp = temp * 0.1;

        printf("Current temperature is %.2f degrees Celsius\n", temp);

        usleep(500000);
    }

    close(file);
    return 0;
}