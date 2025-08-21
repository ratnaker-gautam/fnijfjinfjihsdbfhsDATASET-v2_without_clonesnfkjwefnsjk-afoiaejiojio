//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <math.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/time.h>
#include <linux/joystick.h>

#define DEG_TO_RAD 0.0174532925

int main(int argc, char *argv[]) {
    int fd;
    struct js_event event;
    int on = 0;

    fd = open("/dev/input/js0", O_RDONLY);

    if (fd < 0) {
        printf("Error opening joystick device\n");
        exit(1);
    }

    while (1) {
        read(fd, &event, sizeof(struct js_event));

        switch (event.type & ~0x80) {
        case JS_EVENT_BUTTON:
            if (event.value) {
                printf("Button %d pressed\n", event.number);
            } else {
                printf("Button %d released\n", event.number);
            }
            break;
        case JS_EVENT_AXIS:
            if (event.value < -3200) {
                printf("Left stick down\n");
            } else if (event.value > 3200) {
                printf("Left stick up\n");
            } else if (event.value < -3200 + 100) {
                printf("Left stick left\n");
            } else if (event.value > 3200 - 100) {
                printf("Left stick right\n");
            }

            if (event.number == 1) {
                if (event.value < -3200) {
                    printf("Right stick down\n");
                } else if (event.value > 3200) {
                    printf("Right stick up\n");
                } else if (event.value < -3200 + 100) {
                    printf("Right stick left\n");
                } else if (event.value > 3200 - 100) {
                    printf("Right stick right\n");
                }
            }
            break;
        default:
            break;
        }
    }

    close(fd);
    return 0;
}