//Falcon2-11B DATASET v1.0 Category: Smart home light control ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/input.h>
#include <string.h>

#define KEY_UP 0x1003
#define KEY_DOWN 0x1004
#define KEY_LEFT 0x1005
#define KEY_RIGHT 0x1006
#define KEY_SELECT 0x1007
#define KEY_START 0x1008
#define KEY_L1 0x1009
#define KEY_L2 0x100a
#define KEY_L3 0x100b
#define KEY_R1 0x100c
#define KEY_R2 0x100d
#define KEY_R3 0x100e
#define KEY_MENU 0x100f

void print_key_status(struct input_event *event) {
    printf("%s\n", event->type == EV_KEY? event->code : "none");
}

int main(void) {
    int fd, rc;
    struct input_event event;

    fd = open("/dev/input/js0", O_RDONLY);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    while (1) {
        if ((rc = read(fd, &event, sizeof(event))) <= 0) {
            if (rc < 0)
                perror("read");
            break;
        }

        switch (event.type) {
            case EV_KEY:
                if (event.code == KEY_UP) {
                    printf("UP\n");
                    // Code to control light here
                } else if (event.code == KEY_DOWN) {
                    printf("DOWN\n");
                    // Code to control light here
                } else if (event.code == KEY_LEFT) {
                    printf("LEFT\n");
                    // Code to control light here
                } else if (event.code == KEY_RIGHT) {
                    printf("RIGHT\n");
                    // Code to control light here
                } else if (event.code == KEY_SELECT) {
                    printf("SELECT\n");
                    // Code to control light here
                } else if (event.code == KEY_START) {
                    printf("START\n");
                    // Code to control light here
                } else if (event.code == KEY_L1) {
                    printf("L1\n");
                    // Code to control light here
                } else if (event.code == KEY_L2) {
                    printf("L2\n");
                    // Code to control light here
                } else if (event.code == KEY_L3) {
                    printf("L3\n");
                    // Code to control light here
                } else if (event.code == KEY_R1) {
                    printf("R1\n");
                    // Code to control light here
                } else if (event.code == KEY_R2) {
                    printf("R2\n");
                    // Code to control light here
                } else if (event.code == KEY_R3) {
                    printf("R3\n");
                    // Code to control light here
                } else if (event.code == KEY_MENU) {
                    printf("MENU\n");
                    // Code to control light here
                } else {
                    printf("unknown key 0x%04x\n", event.code);
                }
                break;
            default:
                break;
        }
    }

    close(fd);
    return 0;
}