//MISTRAL-7B DATASET v1.0 Category: Temperature monitor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <linux/i2c-dev.h>
#include <sys/ioctl.h>

#define I2C_ADDR 0x27

void die(const char *msg) {
  perror(msg);
  exit(1);
}

int main(int argc, char **argv) {
  int fd, ret;
  char buf[3];

  if (argc != 2) {
    fprintf(stderr, "Usage: %s <temp_filename>\n", argv[0]);
    exit(1);
  }

  fd = open("/dev/i2c-1", O_RDWR);
  if (fd < 0) die("Cannot open i2c bus");

  if (ioctl(fd, I2C_SLAVE, I2C_ADDR) < 0) die("Couldn't open slave i2c address");

  buf[0] = 0x01; // command for temperature measurement
  ret = write(fd, &buf, 1);
  if (ret != 1) die("Error writing to slave");

  usleep(250000); // wait for temperature measurement to be done

  buf[0] = 0x00; // command for reading 2 bytes of temperature data
  ret = write(fd, &buf, 1);
  if (ret != 1) die("Error writing to slave");

  ret = read(fd, buf, 2);
  if (ret != 2) die("Error reading from slave");

  close(fd);

  int temp_raw = (buf[0] << 8 | buf[1]);
  float temp_celsius = (float)(temp_raw / 16.0);

  FILE *fp = fopen(argv[1], "w");
  if (fp == NULL) die("Could not open output file");

  fprintf(fp, "%.2f\n", temp_celsius);
  fclose(fp);

  printf("Temperature written to file: %s\n", argv[1]);
  exit(0);
}