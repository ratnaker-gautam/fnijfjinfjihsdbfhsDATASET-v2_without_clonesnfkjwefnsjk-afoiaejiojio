//MISTRAL-7B DATASET v1.0 Category: Temperature monitor ; Style: safe
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <linux/i2c-dev.h>

#define I2C_ADDR 0x27 // replace with your I2C sensor address

struct i2c_data {
    int temp_raw;
    float temp_f;
    float temp_c;
};

void print_temp(struct i2c_data temp_data) {
    printf("\n\n===========================================\n");
    printf("|                 Thermometer              |\n");
    printf("|                 ----------------------- |\n");
    printf("|                Temperature:            |\n");
    printf("|                -----------------------|\n");
    printf("|  Fahrenheit: %2.1f°F                    |\n", temp_data.temp_f);
    printf("|  Celsius: %2.1f°C                      |\n", temp_data.temp_c);
    printf("|                -----------------------|\n");
    printf("===========================================\n");
}

int main() {
    int file;
    char buffer[2];
    struct i2c_data temp_data;

    if ((file = open("/dev/i2c-1", O_RDWR)) < 0) {
        perror("Failed to open i2c bus");
        return 1;
    }

    if (ioctl(file, I2C_SLAVE, I2C_ADDR) < 0) {
        perror("Failed to talk to slave");
        close(file);
        return 1;
    }

    while (1) {
        if (ioctl(file, I2C_RDWR, 0x24) < 0) { // read temperature
            perror("Failed to read temperature");
            close(file);
            return 1;
        }

        read(file, buffer, 2);
        temp_data.temp_raw = (buffer[0] << 8 | buffer[1]);

        temp_data.temp_c = (float)temp_data.temp_raw / 16.0;
        temp_data.temp_f = temp_data.temp_c * 1.8 + 32.0;

        print_temp(temp_data);
        sleep(1); // wait for 1 second before reading again
    }

    close(file);
    return 0;
}