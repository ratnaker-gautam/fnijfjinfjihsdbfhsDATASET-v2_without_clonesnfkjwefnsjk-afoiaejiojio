//MISTRAL-7B DATASET v1.0 Category: Smart home light control ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <linux/i2c.h>

#define I2C_ADDR 0x23
#define LED_ON 0x01
#define LED_OFF 0x00

int main(void) {
    int i2c_fd, ret;
    char buffer[2];

    i2c_fd = open("/dev/i2c-1", O_RDWR);
    if (i2c_fd < 0) {
        perror("Failed to open i2c bus");
        exit(EXIT_FAILURE);
    }

    if (ioctl(i2c_fd, I2C_SLAVE, I2C_ADDR) < 0) {
        perror("Failed to select slave address");
        exit(EXIT_FAILURE);
    }

    printf("\n***** SHOCKED SMART HOME LIGHT CONTROL *****\n");

    buffer[0] = 0x01; // Set LED to ON state
    ret = write(i2c_fd, buffer, 1);
    if (ret != 1) {
        perror("Failed to write to slave device");
        exit(EXIT_FAILURE);
    }

    printf("***** LIGHT IS ON *****\n");
    sleep(3);

    buffer[0] = 0x00; // Set LED to OFF state
    ret = write(i2c_fd, buffer, 1);
    if (ret != 1) {
        perror("Failed to write to slave device");
        exit(EXIT_FAILURE);
    }

    printf("***** LIGHT IS OFF *****\n");
    sleep(3);

    buffer[0] = 0x01; // Set LED to ON state
    ret = write(i2c_fd, buffer, 1);
    if (ret != 1) {
        perror("Failed to write to slave device");
        exit(EXIT_FAILURE);
    }

    printf("***** LIGHT IS BACK ON! BUT WAIT... *****\n");
    sleep(1);

    buffer[0] = LED_OFF;
    ret = write(i2c_fd, buffer, 1);
    if (ret != 1) {
        perror("Failed to write to slave device");
        exit(EXIT_FAILURE);
    }

    printf("***** SURPRISE! LIGHT JUST TURNED OFF! *****\n");
    sleep(3);

    buffer[0] = LED_ON;
    ret = write(i2c_fd, buffer, 1);
    if (ret != 1) {
        perror("Failed to write to slave device");
        exit(EXIT_FAILURE);
    }

    printf("***** AND IT'S BACK ON AGAIN! *****\n");

    close(i2c_fd);
    return EXIT_SUCCESS;
}