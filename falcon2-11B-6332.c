//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <termios.h>
#include <errno.h>

int main(int argc, char **argv) {
    int fd, old_settings, new_settings;
    struct termios old_termios, new_termios;
    int axis_values[6] = {0};

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <joystick_device>\n", argv[0]);
        return 1;
    }

    fd = open(argv[1], O_RDWR | O_NONBLOCK);
    if (fd == -1) {
        perror("open");
        return 1;
    }

    tcgetattr(fd, &old_settings);
    new_termios = old_termios;
    new_termios.c_lflag &= ~(ICANON | ECHO);
    new_termios.c_cc[VTIME] = 0;
    new_termios.c_cc[VMIN] = 0;
    tcsetattr(fd, TCSANOW, &new_termios);

    for (;;) {
        int n = read(fd, axis_values, sizeof(axis_values));
        if (n <= 0) {
            perror("read");
            break;
        }

        int i;
        for (i = 0; i < 6; i++) {
            printf("%d ", axis_values[i]);
        }
        printf("\n");
        fflush(stdout);
    }

    tcsetattr(fd, TCSANOW, &old_termios);
    close(fd);
    return 0;
}