//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <math.h>

#define TEMPERATURE_SENSOR_ADDRESS 0x4A
#define TEMPERATURE_REGISTER 0x00

// Function to initialize the temperature sensor
void init_temperature_sensor() {
    int file;
    char filename[10] = "/dev/i2c-1";
    file = open(filename, O_RDWR);

    if (file < 0) {
        printf("Failed to access i2c bus.\n");
        exit(1);
    }

    if (ioctl(file, I2C_SLAVE, TEMPERATURE_SENSOR_ADDRESS) < 0) {
        printf("Failed to acquire bus access and/or talk to slave.\n");
        exit(1);
    }

    close(file);
}

// Function to read the temperature from the sensor
float read_temperature() {
    int file;
    char filename[10] = "/dev/i2c-1";
    file = open(filename, O_RDWR);

    if (file < 0) {
        printf("Failed to access i2c bus.\n");
        exit(1);
    }

    if (ioctl(file, I2C_SLAVE, TEMPERATURE_SENSOR_ADDRESS) < 0) {
        printf("Failed to acquire bus access and/or talk to slave.\n");
        exit(1);
    }

    unsigned char data[2];
    if (read(file, data, 2)!= 2) {
        printf("Failed to read from temperature sensor.\n");
        exit(1);
    }

    close(file);

    float temperature = ((data[0] << 8) | data[1]) / 16.0;
    temperature -= 25.0;
    return temperature;
}

// Main function
int main() {
    init_temperature_sensor();

    while (1) {
        float temperature = read_temperature();
        printf("Current temperature: %.2f °C\n", temperature);
        usleep(500000);
    }

    return 0;
}