//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <linux/types.h>

#define I2C_SLAVE_FORCE 0x0706
#define I2C_SLAVE 0x0703
#define I2C_F_10BIT_ADDR 0x8000

int file;
char *filename = "/dev/i2c-1";

int init() {
    if ((file = open(filename, O_RDWR)) < 0) {
        printf("Failed to open the file.\n");
        exit(1);
    }
    if (ioctl(file, I2C_SLAVE, 0x4D) < 0) {
        printf("Failed to acquire bus access and/or talk to slave.\n");
        exit(1);
    }
    return 0;
}

int read_temp() {
    unsigned char buf[2] = {0x06, 0};
    if (write(file, buf, 2)!= 2) {
        printf("Failed to write to the file.\n");
        exit(1);
    }
    usleep(10000);
    if (read(file, buf, 2)!= 2) {
        printf("Failed to read from the file.\n");
        exit(1);
    }
    int temp = buf[0] | (buf[1] << 8);
    return temp;
}

void close_file() {
    close(file);
}

int main() {
    init();
    while (1) {
        int temp = read_temp();
        printf("Temperature: %d\n", temp);
        usleep(500000);
    }
    close_file();
    return 0;
}