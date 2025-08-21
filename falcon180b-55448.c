//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>

#define SENSOR_ADDRESS 0x28
#define TEMP_REGISTER 0x00
#define PWR_REGISTER 0x06
#define RESET_REGISTER 0x07
#define CONFIG_REGISTER 0x0F
#define CONFIG_MASK 0x20
#define CONFIG_DEFAULT 0x00
#define CONFIG_ALERT 0x20
#define CONFIG_MASK_SHIFT 5

int main() {
    int file;
    int addr = SENSOR_ADDRESS;
    char filename[10] = "/dev/i2c-1";
    unsigned char config = CONFIG_DEFAULT;
    unsigned char buf[10];
    int result;

    file = open(filename, O_RDWR);

    if (file < 0) {
        printf("Failed to open file: %s\n", filename);
        exit(1);
    }

    if (ioctl(file, I2C_SLAVE, addr) < 0) {
        printf("Failed to acquire bus access and/or talk to slave.\n");
        exit(1);
    }

    result = write(file, &config, 1);
    if (result!= 1) {
        printf("Failed to write to sensor.\n");
        exit(1);
    }

    buf[0] = TEMP_REGISTER;
    result = write(file, buf, 1);
    if (result!= 1) {
        printf("Failed to write to sensor.\n");
        exit(1);
    }

    result = read(file, buf, 2);
    if (result!= 2) {
        printf("Failed to read from sensor.\n");
        exit(1);
    }

    close(file);

    printf("Temperature: %d\n", (buf[0] << 8) | buf[1]);

    return 0;
}