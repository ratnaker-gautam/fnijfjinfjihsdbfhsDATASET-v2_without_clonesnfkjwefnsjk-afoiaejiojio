//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define GPIO_PATH "/sys/class/gpio"
#define GPIO_EXPORT "export"
#define GPIO_UNEXPORT "unexport"
#define GPIO_DIRECTION "direction"
#define GPIO_VALUE "value"
#define GPIO_RED "23"
#define GPIO_YELLOW "24"
#define GPIO_GREEN "25"

void write_file(char *path, char *value) {
  int fd = open(path, O_WRONLY);
  if (fd == -1) {
    perror("open");
    exit(EXIT_FAILURE);
  }
  if (write(fd, value, strlen(value)) == -1) {
    perror("write");
    exit(EXIT_FAILURE);
  }
  close(fd);
}

void set_gpio_direction(char *gpio, char *direction) {
  char path[strlen(GPIO_PATH) + strlen(gpio) + strlen(GPIO_DIRECTION) + 1];
  sprintf(path, "%s/gpio%s/%s", GPIO_PATH, gpio, GPIO_DIRECTION);
  write_file(path, direction);
}

void set_gpio_value(char *gpio, char *value) {
  char path[strlen(GPIO_PATH) + strlen(gpio) + strlen(GPIO_VALUE) + 1];
  sprintf(path, "%s/gpio%s/%s", GPIO_PATH, gpio, GPIO_VALUE);
  write_file(path, value);
}

void main_loop() {
  while (1) {
    // Red light on
    set_gpio_value(GPIO_RED, "1");
    // Wait 10 seconds
    sleep(10);
    // Red light off
    set_gpio_value(GPIO_RED, "0");
    // Yellow light on
    set_gpio_value(GPIO_YELLOW, "1");
    // Wait 2 seconds
    sleep(2);
    // Yellow light off
    set_gpio_value(GPIO_YELLOW, "0");
    // Green light on
    set_gpio_value(GPIO_GREEN, "1");
    // Wait 15 seconds
    sleep(15);
    // Green light off
    set_gpio_value(GPIO_GREEN, "0");
  }
}

int main() {
  // Export GPIOs
  write_file("/sys/class/gpio/export", GPIO_RED);
  write_file("/sys/class/gpio/export", GPIO_YELLOW);
  write_file("/sys/class/gpio/export", GPIO_GREEN);
  // Set GPIOs to output
  set_gpio_direction(GPIO_RED, "out");
  set_gpio_direction(GPIO_YELLOW, "out");
  set_gpio_direction(GPIO_GREEN, "out");
  // Set initial GPIO values
  set_gpio_value(GPIO_RED, "0");
  set_gpio_value(GPIO_YELLOW, "0");
  set_gpio_value(GPIO_GREEN, "0");
  // Enter main loop
  main_loop();
  // Unexport GPIOs
  write_file("/sys/class/gpio/unexport", GPIO_RED);
  write_file("/sys/class/gpio/unexport", GPIO_YELLOW);
  write_file("/sys/class/gpio/unexport", GPIO_GREEN);
  return 0;
}