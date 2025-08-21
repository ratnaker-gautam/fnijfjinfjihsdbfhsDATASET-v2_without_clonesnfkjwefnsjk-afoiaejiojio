//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include <inttypes.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <linux/i2c.h>

// I2C address of the LM75B temperature sensor
#define LM75B_I2C_ADDRESS 0x48

// Register addresses of the LM75B temperature sensor
#define LM75B_REG_TEMPERATURE 0x00
#define LM75B_REG_CONFIG     0x01
#define LM75B_REG_HYST       0x02
#define LM75B_REG_OS_POL     0x03

// Configuration register bit masks
#define LM75B_CONFIG_OS_MASK     0x80
#define LM75B_CONFIG_POL_MASK     0x40
#define LM75B_CONFIG_MODE_MASK    0x03

// Mode register values
#define LM75B_MODE_SHUTDOWN      0x00
#define LM75B_MODE_ONE_SHOT      0x01
#define LM75B_MODE_CONTINUOUS    0x03

// Oversampling register values
#define LM75B_OS_1_SHOT          0x00
#define LM75B_OS_2_SAMPLES       0x01
#define LM75B_OS_4_SAMPLES       0x02
#define LM75B_OS_8_SAMPLES       0x03
#define LM75B_OS_16_SAMPLES      0x04
#define LM75B_OS_32_SAMPLES      0x05
#define LM75B_OS_64_SAMPLES      0x06
#define LM75B_OS_128_SAMPLES     0x07

// Hysteresis register values
#define LM75B_HYST_NONE          0x00
#define LM75B_HYST_0_5_DEGC      0x01
#define LM75B_HYST_1_0_DEGC      0x02
#define LM75B_HYST_1_5_DEGC      0x03
#define LM75B_HYST_2_0_DEGC      0x04
#define LM75B_HYST_2_5_DEGC      0x05
#define LM75B_HYST_3_0_DEGC      0x06
#define LM75B_HYST_3_5_DEGC      0x07

// Open the I2C device file
int open_i2c_device(const char *device)
{
    int fd;

    fd = open(device, O_RDWR);
    if (fd < 0) {
        perror("open");
        return -1;
    }

    return fd;
}

// Close the I2C device file
void close_i2c_device(int fd)
{
    close(fd);
}

// Set the I2C slave address
int set_i2c_slave_address(int fd, uint8_t address)
{
    if (ioctl(fd, I2C_SLAVE, address) < 0) {
        perror("ioctl");
        return -1;
    }

    return 0;
}

// Read a register from the I2C device
int read_i2c_register(int fd, uint8_t register_address, uint8_t *data)
{
    if (write(fd, &register_address, 1) != 1) {
        perror("write");
        return -1;
    }

    if (read(fd, data, 1) != 1) {
        perror("read");
        return -1;
    }

    return 0;
}

// Write a register to the I2C device
int write_i2c_register(int fd, uint8_t register_address, uint8_t data)
{
    uint8_t buffer[2];

    buffer[0] = register_address;
    buffer[1] = data;

    if (write(fd, buffer, 2) != 2) {
        perror("write");
        return -1;
    }

    return 0;
}

// Read the temperature from the LM75B temperature sensor
int read_lm75b_temperature(int fd, float *temperature)
{
    uint8_t data[2];

    if (read_i2c_register(fd, LM75B_REG_TEMPERATURE, data) < 0) {
        return -1;
    }

    *temperature = (data[0] << 8) | data[1];
    *temperature *= 0.125;

    return 0;
}

// Configure the LM75B temperature sensor
int configure_lm75b(int fd)
{
    uint8_t config;

    // Set the mode to continuous conversion
    config = LM75B_MODE_CONTINUOUS;

    // Set the oversampling rate to 16 samples
    config |= LM75B_OS_16_SAMPLES << 4;

    // Set the hysteresis to 1.0 degree Celsius
    config |= LM75B_HYST_1_0_DEGC << 1;

    // Set the output polarity to active low
    config |= LM75B_CONFIG_POL_MASK;

    if (write_i2c_register(fd, LM75B_REG_CONFIG, config) < 0) {
        return -1;
    }

    return 0;
}

// Print the temperature in degrees Celsius
void print_temperature(float temperature)
{
    printf("Temperature: %.2f degrees Celsius\n", temperature);
}

int main(int argc, char **argv)
{
    int fd;
    float temperature;

    // Open the I2C device file
    fd = open_i2c_device("/dev/i2c-1");
    if (fd < 0) {
        return -1;
    }

    // Set the I2C slave address
    if (set_i2c_slave_address(fd, LM75B_I2C_ADDRESS) < 0) {
        close_i2c_device(fd);
        return -1;
    }

    // Configure the LM75B temperature sensor
    if (configure_lm75b(fd) < 0) {
        close_i2c_device(fd);
        return -1;
    }

    // Read the temperature from the LM75B temperature sensor
    while (1) {
        if (read_lm75b_temperature(fd, &temperature) < 0) {
            close_i2c_device(fd);
            return -1;
        }

        // Print the temperature in degrees Celsius
        print_temperature(temperature);

        // Sleep for 1 second
        sleep(1);
    }

    // Close the I2C device file
    close_i2c_device(fd);

    return 0;
}