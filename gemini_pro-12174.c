//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>

#define I2C_DEV "/dev/i2c-1"

int main(void) {
    int fd;
    char buf[2];
    float temp;

    fd = open(I2C_DEV, O_RDWR);
    if (fd < 0) {
        perror("open");
        return EXIT_FAILURE;
    }

    if (ioctl(fd, I2C_SLAVE, 0x48) < 0) {
        perror("ioctl");
        close(fd);
        return EXIT_FAILURE;
    }

    while (1) {
        buf[0] = 0x00;
        if (write(fd, buf, 1) != 1) {
            perror("write");
            close(fd);
            return EXIT_FAILURE;
        }

        if (read(fd, buf, 2) != 2) {
            perror("read");
            close(fd);
            return EXIT_FAILURE;
        }

        temp = (buf[0] << 8) | buf[1];
        temp /= 256.0;

        printf("Temperature: %.2f°C\n", temp);
        sleep(1);
    }

    close(fd);
    return EXIT_SUCCESS;
}