//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>

#define I2C_SLAVE "0x4D"

#define WRITE_REG 0x00
#define READ_REG  0x01
#define WRITE_LEN 0x02
#define READ_LEN  0x03

int main(int argc, char *argv[]) {
    int fd;
    char filename[10];
    sprintf(filename, "/dev/i2c-%d", 0);

    fd = open(filename, O_RDWR);

    if (fd < 0) {
        printf("Failed to access i2c bus.\n");
        exit(1);
    }

    if (ioctl(fd, I2C_SLAVE, I2C_SLAVE) < 0) {
        printf("Failed to acquire bus access and/or talk to slave.\n");
        exit(1);
    }

    unsigned char write_data[] = {0x01, 0x02, 0x03};
    unsigned char read_data[3];

    if (write(fd, write_data, sizeof(write_data))!= sizeof(write_data)) {
        printf("Failed to write to slave.\n");
        exit(1);
    }

    if (read(fd, read_data, sizeof(read_data))!= sizeof(read_data)) {
        printf("Failed to read from slave.\n");
        exit(1);
    }

    printf("Read from slave: %x %x %x\n", read_data[0], read_data[1], read_data[2]);

    close(fd);
    return 0;
}