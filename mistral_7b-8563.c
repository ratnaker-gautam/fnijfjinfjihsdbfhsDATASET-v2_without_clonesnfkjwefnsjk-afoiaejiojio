//MISTRAL-7B DATASET v1.0 Category: Temperature monitor ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>

#define I2C_ADDR 0x27 // Change this to your sensor's I2C address

// Function to read data from sensor
int read_sensor() {
  int file;
  unsigned char buffer[2];
  int ret;

  if ((file = open("/dev/i2c-1", O_RDWR)) < 0) {
    perror("Failed to open i2c bus");
    exit(1);
  }

  if (ioctl(file, I2C_SLAVE, I2C_ADDR) < 0) {
    perror("Failed to talk to sensor");
    exit(1);
  }

  buffer[0] = 0x01; // Command to read temperature
  ret = write(file, &buffer, 1);
  if (ret < 0) {
    perror("Failed to write to sensor");
    exit(1);
  }

  ret = read(file, buffer, 2);
  if (ret < 0) {
    perror("Failed to read from sensor");
    exit(1);
  }

  close(file);

  // Combine two bytes into a 16-bit value
  unsigned short temperature = (buffer[0] << 8) | buffer[1];
  return temperature;
}

int main() {
  int temperature;
  double celsius;

  while (1) {
    // Read temperature from sensor
    temperature = read_sensor();

    // Convert temperature from raw value to Celsius
    celsius = (double) temperature / 16.0;

    // Print temperature in a visionary style
    printf("\n\n===============\n");
    printf("| Temperature |\n");
    printf("|     Monitor |\n");
    printf("===============\n");
    printf("| %5.1f °C   |\n", celsius);

    // Sleep for a few seconds before taking next reading
    sleep(5);
  }

  return 0;
}