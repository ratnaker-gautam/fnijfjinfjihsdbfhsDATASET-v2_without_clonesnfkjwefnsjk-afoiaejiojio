//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/joystick.h>

int main() {
    int fd, i;
    struct js_event event;

    if ((fd = open("/dev/input/js0", O_RDONLY)) < 0) {
        perror("open");
        return EXIT_FAILURE;
    }

    while (1) {
        read(fd, &event, sizeof(struct js_event));
        
        if (event.type == JS_EVENT_AXIS) {
            switch (event.number) {
                case 0:
                    printf("Left/Right: %d\n", event.value);
                    break;
                case 1:
                    printf("Forward/Backward: %d\n", event.value);
                    break;
                case 2:
                    printf("Pitch: %d\n", event.value);
                    break;
                case 3:
                    printf("Roll: %d\n", event.value);
                    break;
            }
        } else if (event.type == JS_EVENT_BUTTON) {
            switch (event.number) {
                case 0:
                    printf("Button 0: %d\n", event.value);
                    break;
                case 1:
                    printf("Button 1: %d\n", event.value);
                    break;
                case 2:
                    printf("Button 2: %d\n", event.value);
                    break;
                case 3:
                    printf("Button 3: %d\n", event.value);
                    break;
            }
        }
    }
    
    close(fd);
    return EXIT_SUCCESS;
}