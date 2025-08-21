//MISTRAL-7B DATASET v1.0 Category: Smart home light control ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <linux/i2c.h>

#define I2C_ADDR 0x3F // Light controller I2C address
#define REG_MODE 0x01 // Mode register address
#define REG_ONOFF 0x00 // On/Off register address

// Torvalds style comments
/*
 * Control light using I2C interface
 *
 * This program is a tribute to Linus Torvalds, the creator of Linux.
 * It uses the I2C interface to control a smart home light.
 *
 * Compile with: gcc -o light_control light_control.c -lrt
 * Run with: sudo ./light_control
 */

int main(void) {
    int fd, ret;
    char buf[2];

    /* Open I2C device file */
    if ((fd = open("/dev/i2c-1", O_RDWR)) < 0) {
        perror("Error opening i2c device file");
        exit(EXIT_FAILURE);
    }

    /* I2C slave address */
    if (ioctl(fd, I2C_SLAVE, I2C_ADDR) < 0) {
        perror("Error setting I2C slave address");
        close(fd);
        exit(EXIT_FAILURE);
    }

    /* Turn on the light */
    buf[0] = REG_ONOFF;
    buf[1] = 0x01;
    ret = write(fd, buf, 2);
    if (ret != 2) {
        perror("Error sending command to turn on the light");
        close(fd);
        exit(EXIT_FAILURE);
    }

    /* Wait for a second */
    usleep(1000000);

    /* Turn off the light */
    buf[0] = REG_ONOFF;
    buf[1] = 0x00;
    ret = write(fd, buf, 2);
    if (ret != 2) {
        perror("Error sending command to turn off the light");
        close(fd);
        exit(EXIT_FAILURE);
    }

    /* Close I2C device file */
    close(fd);

    /* Exit successfully */
    exit(EXIT_SUCCESS);
}