//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/joystick.h>

#define JOY_DEV "/dev/input/js0"

int main(int argc, char **argv)
{
    int fd, i, num_of_axes, num_of_buttons;
    char name[128];
    struct js_event event;

    if ((fd = open(JOY_DEV, O_RDONLY)) == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    if (ioctl(fd, JSIOCGAXES, &num_of_axes) == -1) {
        perror("JSIOCGAXES");
        exit(EXIT_FAILURE);
    }

    if (ioctl(fd, JSIOCGBUTTONS, &num_of_buttons) == -1) {
        perror("JSIOCGBUTTONS");
        exit(EXIT_FAILURE);
    }

    if (ioctl(fd, JSIOCGNAME(128), name) == -1) {
        perror("JSIOCGNAME");
        exit(EXIT_FAILURE);
    }

    printf("Joystick %s has %d axes and %d buttons.\n", name, num_of_axes, num_of_buttons);

    while (1) {
        if (read(fd, &event, sizeof(struct js_event)) == -1) {
            perror("read");
            exit(EXIT_FAILURE);
        }

        printf("Event: type %d, number %d, value %d\n", event.type, event.number, event.value);

        if (event.type == JS_EVENT_BUTTON && event.value == 1) {
            printf("Button %d pressed.\n", event.number);
        } else if (event.type == JS_EVENT_BUTTON && event.value == 0) {
            printf("Button %d released.\n", event.number);
        } else if (event.type == JS_EVENT_AXIS) {
            printf("Axis %d moved to %d.\n", event.number, event.value);
        }
    }

    close(fd);

    return EXIT_SUCCESS;
}