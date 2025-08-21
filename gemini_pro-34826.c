//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/joystick.h>

#define JOY_DEV "/dev/input/js0"

int main(int argc, char **argv)
{
    int joy_fd, num_of_axes, num_of_buttons;
    char name_of_joystick[80];
    struct js_event js;

    if (argc > 1) {
        joy_fd = open(argv[1], O_RDONLY | O_NONBLOCK);
        if (joy_fd == -1) {
            perror("open");
            exit(EXIT_FAILURE);
        }
    } else {
        joy_fd = open(JOY_DEV, O_RDONLY | O_NONBLOCK);
        if (joy_fd == -1) {
            perror("open");
            exit(EXIT_FAILURE);
        }
    }

    ioctl(joy_fd, JSIOCGNAME(80), name_of_joystick);
    printf("Joystick: %s\n", name_of_joystick);

    ioctl(joy_fd, JSIOCGAXES, &num_of_axes);
    printf("Number of axes: %d\n", num_of_axes);

    ioctl(joy_fd, JSIOCGBUTTONS, &num_of_buttons);
    printf("Number of buttons: %d\n", num_of_buttons);

    while (1) {
        read(joy_fd, &js, sizeof(struct js_event));

        switch (js.type) {
        case JS_EVENT_AXIS:
            printf("Axis %d: %d\n", js.number, js.value);
            break;
        case JS_EVENT_BUTTON:
            printf("Button %d: %d\n", js.number, js.value);
            break;
        }
    }

    close(joy_fd);

    return EXIT_SUCCESS;
}