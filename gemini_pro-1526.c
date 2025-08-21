//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/joystick.h>

#define JOY_DEV "/dev/input/js0"

int main() {
    int fd, res;
    struct js_event e;

    // Open the joystick device
    fd = open(JOY_DEV, O_RDONLY);
    if (fd < 0) {
        perror("open");
        return -1;
    }

    // Read events from the joystick
    while (1) {
        res = read(fd, &e, sizeof(e));
        if (res < 0) {
            perror("read");
            break;
        }

        // Check the event type
        switch (e.type) {
            case JS_EVENT_AXIS:
                // Handle axis events
                switch (e.number) {
                    case 0:
                        // Left-right axis
                        printf("Left-right axis: %d\n", e.value);
                        break;
                    case 1:
                        // Up-down axis
                        printf("Up-down axis: %d\n", e.value);
                        break;
                    case 2:
                        // Trigger axis
                        printf("Trigger axis: %d\n", e.value);
                        break;
                    default:
                        printf("Unknown axis: %d\n", e.number);
                        break;
                }
                break;
            case JS_EVENT_BUTTON:
                // Handle button events
                printf("Button %d pressed: %d\n", e.number, e.value);
                break;
            default:
                // Handle other events
                printf("Unknown event: %d\n", e.type);
                break;
        }
    }

    // Close the joystick device
    close(fd);

    return 0;
}