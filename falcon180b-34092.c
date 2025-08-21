//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/types.h>
#include <linux/i2c-dev.h>

#define I2C_SLAVE 0x10
#define I2C_READ 0x20
#define I2C_WRITE 0x40
#define I2C_IOCTL_RDWR 0x0706

#define TEMP_REGISTER 0x00
#define TEMP_RESOLUTION 0.0625

int main() {
    int file;
    char filename[10] = "/dev/i2c-1";
    int adapter_num = 1;
    int addr = 0x4a;
    int16_t temperature;
    time_t start, end;
    double elapsed_time;

    file = open(filename, O_RDWR);

    if (file < 0) {
        printf("Error: Unable to open file %s\n", filename);
        exit(1);
    }

    if (ioctl(file, I2C_SLAVE, addr) < 0) {
        printf("Error: Unable to acquire bus access and/or talk to slave.\n");
        exit(1);
    }

    while (1) {
        start = time(NULL);
        if (read(file, &temperature, sizeof(temperature))!= sizeof(temperature)) {
            printf("Error: Failed to read from device.\n");
            exit(1);
        }
        end = time(NULL);
        elapsed_time = difftime(end, start);

        printf("Current temperature: %.2f °C (%.2f °F)\n", temperature * TEMP_RESOLUTION, (temperature * TEMP_RESOLUTION * 9.0 / 5.0) + 32.0);
        printf("Elapsed time: %.3f seconds\n\n", elapsed_time);

        usleep(1000000); // Sleep for 1 second
    }

    close(file);
    return 0;
}