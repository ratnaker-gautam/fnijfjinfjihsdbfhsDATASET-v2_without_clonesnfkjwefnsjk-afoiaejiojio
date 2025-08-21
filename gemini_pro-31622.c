//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>

#define GPIO_PATH "/sys/class/gpio"

int main() {
  int fd_red, fd_yellow, fd_green;
  char buf[10];

  // Export the GPIO pins
  fd_red = open(GPIO_PATH "/export", O_WRONLY);
  write(fd_red, "23", 2);
  close(fd_red);

  fd_yellow = open(GPIO_PATH "/export", O_WRONLY);
  write(fd_yellow, "24", 2);
  close(fd_yellow);

  fd_green = open(GPIO_PATH "/export", O_WRONLY);
  write(fd_green, "25", 2);
  close(fd_green);

  // Set the GPIO pins to output mode
  fd_red = open(GPIO_PATH "/gpio23/direction", O_WRONLY);
  write(fd_red, "out", 3);
  close(fd_red);

  fd_yellow = open(GPIO_PATH "/gpio24/direction", O_WRONLY);
  write(fd_yellow, "out", 3);
  close(fd_yellow);

  fd_green = open(GPIO_PATH "/gpio25/direction", O_WRONLY);
  write(fd_green, "out", 3);
  close(fd_green);

  // Set the GPIO pins to initial state
  fd_red = open(GPIO_PATH "/gpio23/value", O_WRONLY);
  write(fd_red, "0", 1);
  close(fd_red);

  fd_yellow = open(GPIO_PATH "/gpio24/value", O_WRONLY);
  write(fd_yellow, "0", 1);
  close(fd_yellow);

  fd_green = open(GPIO_PATH "/gpio25/value", O_WRONLY);
  write(fd_green, "0", 1);
  close(fd_green);

  // Main loop
  while (1) {
    // Red light on
    fd_red = open(GPIO_PATH "/gpio23/value", O_WRONLY);
    write(fd_red, "1", 1);
    close(fd_red);

    // Delay for 3 seconds
    sleep(3);

    // Red light off
    fd_red = open(GPIO_PATH "/gpio23/value", O_WRONLY);
    write(fd_red, "0", 1);
    close(fd_red);

    // Yellow light on
    fd_yellow = open(GPIO_PATH "/gpio24/value", O_WRONLY);
    write(fd_yellow, "1", 1);
    close(fd_yellow);

    // Delay for 1 second
    sleep(1);

    // Yellow light off
    fd_yellow = open(GPIO_PATH "/gpio24/value", O_WRONLY);
    write(fd_yellow, "0", 1);
    close(fd_yellow);

    // Green light on
    fd_green = open(GPIO_PATH "/gpio25/value", O_WRONLY);
    write(fd_green, "1", 1);
    close(fd_green);

    // Delay for 5 seconds
    sleep(5);

    // Green light off
    fd_green = open(GPIO_PATH "/gpio25/value", O_WRONLY);
    write(fd_green, "0", 1);
    close(fd_green);
  }

  // Unexport the GPIO pins
  fd_red = open(GPIO_PATH "/unexport", O_WRONLY);
  write(fd_red, "23", 2);
  close(fd_red);

  fd_yellow = open(GPIO_PATH "/unexport", O_WRONLY);
  write(fd_yellow, "24", 2);
  close(fd_yellow);

  fd_green = open(GPIO_PATH "/unexport", O_WRONLY);
  write(fd_green, "25", 2);
  close(fd_green);

  return 0;
}