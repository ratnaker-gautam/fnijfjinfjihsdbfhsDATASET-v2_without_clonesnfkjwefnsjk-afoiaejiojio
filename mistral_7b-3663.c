//MISTRAL-7B DATASET v1.0 Category: Smart home light control ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <linux/i2c.h>

#define I2C_ADDR 0x3F // Smart home light I2C address
#define LED_ON 0x01
#define LED_OFF 0x00

int main(int argc, char *argv[]) {
    int file;
    int ret;
    char buff[2];

    if ((file = open("/dev/i2c-1", O_RDWR)) < 0) {
        perror("Unable to open i2c device");
        exit(1);
    }

    if (ioctl(file, I2C_SLAVE, I2C_ADDR) < 0) {
        perror("Unable to access i2c device");
        exit(1);
    }

    printf("*** SHocked SmArT hOmE LiGht CoNtRoL ***\n");
    printf("*****************************************\n");
    printf("*                                       *\n");
    printf("*         Welcome to my shocking world!    *\n");
    printf("*                                       *\n");
    printf("*****************************************\n");

    // Shocking sequence starts here...
    while (1) {
        buff[0] = LED_ON;
        ret = write(file, buff, 1);
        if (ret != 1) {
            perror("Failed to turn on the light");
            exit(1);
        }

        sleep(1); // Wait for 1 second

        buff[0] = LED_OFF;
        ret = write(file, buff, 1);
        if (ret != 1) {
            perror("Failed to turn off the light");
            exit(1);
        }

        sleep(1); // Wait for 1 second

        printf("* SHOCK! *\n");
        printf("*        *\n");
        printf("* SHOCK! *\n");
        printf("*        *\n");

        system("aplay shock.wav"); // Play a shock sound effect

        sleep(2); // Wait for 2 seconds
    }

    close(file);

    return 0;
}