//Code Llama-13B DATASET v1.0 Category: Smart home light control ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <termios.h>
#include <errno.h>

#define LIGHT_PIN 13
#define BRIGHTNESS_PIN 12

int main(void) {
  int light_fd, brightness_fd;
  char buffer[100];

  light_fd = open("/dev/light", O_WRONLY);
  brightness_fd = open("/dev/brightness", O_WRONLY);

  if (light_fd == -1 || brightness_fd == -1) {
    printf("Failed to open light/brightness device\n");
    return 1;
  }

  while (1) {
    printf("Enter light state (on/off): ");
    fgets(buffer, 100, stdin);
    if (strcmp(buffer, "on\n") == 0) {
      write(light_fd, "1", 1);
    } else if (strcmp(buffer, "off\n") == 0) {
      write(light_fd, "0", 1);
    } else {
      printf("Invalid light state\n");
    }

    printf("Enter brightness (0-100): ");
    fgets(buffer, 100, stdin);
    int brightness = atoi(buffer);
    if (brightness < 0 || brightness > 100) {
      printf("Invalid brightness value\n");
      continue;
    }

    char brightness_str[10];
    sprintf(brightness_str, "%d", brightness);
    write(brightness_fd, brightness_str, strlen(brightness_str));
  }

  close(light_fd);
  close(brightness_fd);

  return 0;
}