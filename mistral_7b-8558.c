//MISTRAL-7B DATASET v1.0 Category: Temperature monitor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <linux/i2c.h>

#define I2C_ADDR 0x27

int main() {
    int file;
    char rdata[2];
    char wdata[2];

    if ((file = open("/dev/i2c-1", O_RDWR)) < 0) {
        perror("Can't open i2c-1\n");
        exit(1);
    }

    if (ioctl(file, I2C_SLAVE, I2C_ADDR) < 0) {
        perror("Can't talk to slave.\n");
        exit(1);
    }

    wdata[0] = 0x23; // read temperature
    wdata[1] = 0x00;

    if (write(file, wdata, 2) != 2) {
        perror("Failed to write to slave.\n");
        exit(1);
    }

    while (1) {
        if (read(file, rdata, 2) != 2) {
            perror("Failed to read from slave.\n");
            exit(1);
        }

        if (rdata[0] & 0x01) {
            printf("The secret temple is revealing itself.\n");
        }

        if (rdata[1] > 35) {
            printf("The dragon is getting restless.\n");
        }

        if (rdata[1] > 40) {
            printf("The lava is about to boil over!\n");
            exit(1);
        }

        usleep(100000); // wait 100ms before taking next reading
    }

    close(file);
    return 0;
}