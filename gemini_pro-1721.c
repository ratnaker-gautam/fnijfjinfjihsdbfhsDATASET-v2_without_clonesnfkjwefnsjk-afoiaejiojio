//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <linux/i2c.h>

#define I2C_BUS "/dev/i2c-1"
#define I2C_ADDR 0x48
#define TEMP_REG 0x00
#define CONFIG_REG 0x01
#define STATUS_REG 0x08
#define TEMP_RESOLUTION_12BIT 0x00
#define TEMP_RESOLUTION_11BIT 0x20
#define TEMP_RESOLUTION_10BIT 0x40
#define TEMP_RESOLUTION_9BIT 0x60
#define TEMP_RESOLUTION_8BIT 0x80
#define TEMP_RESOLUTION_16BIT 0xc0

int main(int argc, char **argv) {
  int fd;
  unsigned char buf[2];
  int temp;

  if ((fd = open(I2C_BUS, O_RDWR)) < 0) {
    perror("open");
    exit(1);
  }

  if (ioctl(fd, I2C_SLAVE, I2C_ADDR) < 0) {
    perror("ioctl");
    exit(1);
  }

  buf[0] = CONFIG_REG;
  buf[1] = TEMP_RESOLUTION_12BIT;

  if (write(fd, buf, 2) != 2) {
    perror("write");
    exit(1);
  }

  while (1) {
    buf[0] = TEMP_REG;

    if (write(fd, buf, 1) != 1) {
      perror("write");
      continue;
    }

    if (read(fd, buf, 2) != 2) {
      perror("read");
      continue;
    }

    temp = (buf[0] << 8) | buf[1];

    printf("Temperature: %.2f C\n", temp / 16.0);

    sleep(1);
  }

  close(fd);

  return 0;
}