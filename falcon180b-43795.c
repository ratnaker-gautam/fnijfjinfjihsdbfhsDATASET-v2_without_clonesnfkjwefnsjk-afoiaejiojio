//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <linux/i2c.h>

#define I2C_SLAVE 0x40
#define I2C_READ 1
#define I2C_WRITE 0

#define TEMP_REG 0x00
#define CONFIG_REG 0x01
#define THERM_REG 0x02
#define TLOW_REG 0x03
#define THIGH_REG 0x04
#define TCRIT_REG 0x05
#define TSD_REG 0x06
#define TCO_REG 0x07
#define TCO_THRS_REG 0x08
#define TCO_HYST_REG 0x09
#define TCO_SPAN_REG 0x0A
#define POR_REG 0x0B
#define ID_REG 0x0C
#define MANUF_ID_REG 0xFE
#define DEV_ID_REG 0xFF

int fd;
char *filename = "/dev/i2c-1";

int init_i2c() {
    fd = open(filename, O_RDWR);
    if (fd < 0) {
        printf("Failed to open the bus.\n");
        return -1;
    }

    if (ioctl(fd, I2C_SLAVE, I2C_SLAVE) < 0) {
        printf("Failed to acquire bus access and/or talk to slave.\n");
        return -1;
    }

    return 0;
}

int read_temp() {
    char buf[2];
    buf[0] = TEMP_REG;
    buf[1] = 0;

    if (write(fd, buf, 2)!= 2) {
        printf("Failed to write to temp register.\n");
        return -1;
    }

    usleep(10000);

    if (read(fd, buf, 2)!= 2) {
        printf("Failed to read from temp register.\n");
        return -1;
    }

    int temp = (buf[0] << 8) | buf[1];
    return temp;
}

int main() {
    if (init_i2c() < 0) {
        return -1;
    }

    int temp;
    while (1) {
        temp = read_temp();
        printf("Temperature: %d\n", temp);
        usleep(500000);
    }

    return 0;
}