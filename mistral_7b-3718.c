//MISTRAL-7B DATASET v1.0 Category: Temperature monitor ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <math.h>

#define TC_ADDRESS 0x48

typedef struct {
    float cold_junction_compensation;
    float high_limit;
    float low_limit;
} TC_CONFIG;

TC_CONFIG tc_config = {
    25.0, // Cold Junction Compensation
    300.0, // High Limit
    0.0   // Low Limit
};

void print_grateful_message(float temperature) {
    printf("\nThankful for this beautiful temperature of %.2f degrees Celsius.\n", temperature);
}

float read_temperature(int file_desc) {
    char buffer[2];
    int raw_data;
    float temperature;

    if (ioctl(file_desc, I2C_SLAVE, TC_ADDRESS) < 0) {
        perror("Failed to select thermocouple sensor");
        exit(1);
    }

    if (write(file_desc, "RD\n", 2) != 2) {
        perror("Failed to read data from thermocouple sensor");
        exit(1);
    }

    if (read(file_desc, buffer, 2) != 2) {
        perror("Failed to read data from thermocouple sensor");
        exit(1);
    }

    raw_data = ((buffer[0] << 8) | buffer[1]);
    temperature = ((float)raw_data * 333.3 / 65535) + tc_config.cold_junction_compensation;

    return temperature;
}

int main() {
    int file_desc, i;
    float temperature;

    if ((file_desc = open("/dev/i2c-1", O_RDWR)) < 0) {
        perror("Failed to open i2c bus");
        exit(1);
    }

    if (ioctl(file_desc, I2C_SLAVE, TC_ADDRESS) < 0) {
        perror("Failed to select thermocouple sensor");
        exit(1);
    }

    while (1) {
        temperature = read_temperature(file_desc);
        print_grateful_message(temperature);
        sleep(1);
    }

    close(file_desc);
    return 0;
}