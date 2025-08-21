//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/input.h>

#define JOYSTICK_PATH "/dev/input/js0"
#define AXIS_RIGHT 1
#define AXIS_DOWN 2
#define BUTTON_RIGHT 3
#define BUTTON_UP 4

// define joystick axis and button values
int joystick_values[5] = {0, 0, 0, 0, 0};

int main()
{
    int fd, ret, axis, value, button, i;
    struct input_event event;

    // open joystick device
    fd = open(JOYSTICK_PATH, O_RDONLY);
    if (fd < 0) {
        perror("Unable to open joystick device");
        return 1;
    }

    // read joystick axis and button values
    while (1) {
        ret = read(fd, &event, sizeof(event));
        if (ret < 0) {
            perror("Unable to read joystick event");
            return 1;
        }

        // get joystick axis value
        axis = event.type == EV_ABS? event.code : -1;
        if (axis == AXIS_RIGHT) {
            joystick_values[AXIS_RIGHT] = event.value;
        }
        else if (axis == AXIS_DOWN) {
            joystick_values[AXIS_DOWN] = event.value;
        }

        // get joystick button value
        button = event.type == EV_KEY? event.value : -1;
        if (button == BUTTON_RIGHT) {
            joystick_values[BUTTON_RIGHT] = 1;
        }
        else if (button == BUTTON_UP) {
            joystick_values[BUTTON_UP] = 1;
        }
    }

    close(fd);

    printf("Joystick values: ");
    for (i = 0; i < 5; i++) {
        if (joystick_values[i] > 0) {
            printf("%d ", joystick_values[i]);
        }
    }
    printf("\n");

    return 0;
}