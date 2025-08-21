//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/joystick.h>

#define JS_EVENT_BUTTON 0x01
#define JS_EVENT_AXIS 0x02
#define JS_EVENT_INIT 0x80

#define UP 0
#define RIGHT 1
#define DOWN 2
#define LEFT 3

int main() {
  int fd;
  char *device = "/dev/input/js0";
  struct js_event e;

  fd = open(device, O_RDONLY);
  if (fd == -1) {
    perror("open");
    return EXIT_FAILURE;
  }

  while (1) {
    read(fd, &e, sizeof(e));

    switch (e.type) {
      case JS_EVENT_BUTTON:
        if (e.number == 0 && e.value == 1) {
          printf("Button 0 pressed\n");
        }
        break;
      case JS_EVENT_AXIS:
        switch (e.number) {
          case 0:
            if (e.value < -32767) {
              printf("Left\n");
            } else if (e.value > 32767) {
              printf("Right\n");
            }
            break;
          case 1:
            if (e.value < -32767) {
              printf("Up\n");
            } else if (e.value > 32767) {
              printf("Down\n");
            }
            break;
        }
        break;
    }
  }

  close(fd);
  return EXIT_SUCCESS;
}