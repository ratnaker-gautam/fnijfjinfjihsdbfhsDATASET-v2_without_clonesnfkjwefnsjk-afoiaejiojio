//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>

#define SLAVE_ADDRESS 0x48
#define TEMP_REGISTER 0x00

// Function to initialize the temperature sensor
void init_temp_sensor() {
    int file;
    char filename[10] = "/dev/i2c-1";
    file = open(filename, O_RDWR);
    if (file < 0) {
        printf("Error opening file\n");
        exit(1);
    }

    if (ioctl(file, I2C_SLAVE, SLAVE_ADDRESS) < 0) {
        printf("Error setting slave address\n");
        exit(1);
    }
}

// Function to read the temperature data from the sensor
int read_temp_data() {
    char buf[2] = {0};
    int file, nbytes;
    file = open("/dev/i2c-1", O_RDWR);
    if (file < 0) {
        printf("Error opening file\n");
        exit(1);
    }

    buf[0] = TEMP_REGISTER;
    if (write(file, buf, 1)!= 1) {
        printf("Error writing to file\n");
        exit(1);
    }

    usleep(10000);

    if (read(file, buf, 2)!= 2) {
        printf("Error reading from file\n");
        exit(1);
    }

    close(file);

    int temp_data = (buf[0] << 8) | buf[1];
    return temp_data;
}

// Function to convert the temperature data to Celsius
float convert_temp_data(int temp_data) {
    float temp_celsius = (temp_data / 65536.0) * 165.0 - 40.0;
    return temp_celsius;
}

// Main function to continuously monitor the temperature
int main() {
    init_temp_sensor();

    while (1) {
        int temp_data = read_temp_data();
        float temp_celsius = convert_temp_data(temp_data);
        printf("Current temperature: %.2f°C\n", temp_celsius);
        usleep(500000);
    }

    return 0;
}