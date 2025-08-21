//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/joystick.h>

#define JS_EVENT_BUTTON 0x01
#define JS_EVENT_AXIS 0x02

#define JS_BTN_0 0x01

int main(int argc, char **argv) {
    int fd;
    struct js_event event;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <joystick device>\n", argv[0]);
        return EXIT_FAILURE;
    }

    fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    while (1) {
        if (read(fd, &event, sizeof(event)) == -1) {
            perror("read");
            break;
        }

        switch (event.type) {
            case JS_EVENT_BUTTON:
                if (event.number == JS_BTN_0) {
                    printf("Button 0 pressed\n");
                }
                break;
            case JS_EVENT_AXIS:
                if (event.number == 0) {
                    printf("X axis: %d\n", event.value);
                } else if (event.number == 1) {
                    printf("Y axis: %d\n", event.value);
                }
                break;
            default:
                break;
        }
    }

    close(fd);
    return EXIT_SUCCESS;
}