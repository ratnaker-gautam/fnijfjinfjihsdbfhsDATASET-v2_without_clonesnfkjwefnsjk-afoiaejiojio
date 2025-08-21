//MISTRAL-7B DATASET v1.0 Category: Smart home automation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <linux/i2c.h>

#define I2C_ADDR 0x27 // Change this to your specific I2C address

typedef struct {
    int fd;
    int power;
    int temp;
} Thermostat;

Thermostat thermostat;

int main(void) {
    int ret;
    char buffer[2];

    // Open I2C device
    if ((thermostat.fd = open("/dev/i2c-1", O_RDWR)) < 0) {
        perror("Failed to open i2c bus");
        exit(1);
    }

    // Attach slave
    if (ioctl(thermostat.fd, I2C_SLAVE, I2C_ADDR) < 0) {
        perror("Failed to attach slave address");
        exit(1);
    }

    printf("Connected to thermostat at address 0x%x\n", I2C_ADDR);

    // Initialize thermostat
    ret = initialize_thermostat(&thermostat);
    if (ret < 0) {
        perror("Failed to initialize thermostat");
        exit(1);
    }

    while (1) {
        // Read temperature
        buffer[0] = 0x01;
        write(thermostat.fd, &buffer, 1);
        read(thermostat.fd, &buffer, 2);
        thermostat.temp = buffer[1] << 8 | buffer[0];

        // Control power
        printf("Current temperature: %d degrees Celsius\n", thermostat.temp);
        if (thermostat.temp > 25) {
            set_power(&thermostat, 0);
        } else {
            set_power(&thermostat, 1);
        }

        sleep(10); // Adjust this to your desired polling interval
    }

    // Close I2C device
    close(thermostat.fd);

    return 0;
}

int initialize_thermostat(Thermostat* thermostat) {
    int ret;

    // Read device ID
    char buffer[2];
    buffer[0] = 0x00;
    write(thermostat->fd, &buffer, 1);
    read(thermostat->fd, &buffer, 2);
    if (buffer[0] != 0x10 || buffer[1] != 0x56) {
        perror("Invalid device ID");
        return -1;
    }

    // Set power off
    ret = set_power(thermostat, 0);
    if (ret < 0) {
        perror("Failed to set power off");
        return -1;
    }

    return 0;
}

void set_power(Thermostat* thermostat, int state) {
    char buffer[2];

    buffer[0] = 0x05;
    buffer[1] = state;

    write(thermostat->fd, &buffer, 2);
}