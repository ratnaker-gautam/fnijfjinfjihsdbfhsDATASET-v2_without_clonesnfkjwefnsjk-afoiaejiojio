//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <termios.h>

#define KEY_UP 0x01
#define KEY_DOWN 0x02
#define KEY_LEFT 0x04
#define KEY_RIGHT 0x08

#define PI 3.14159265

int main() {
    struct termios old_settings, new_settings;
    struct termios new_settings_no_echo;
    int fd;
    int joystick_fd = open("/dev/input/js0", O_RDONLY);
    int read_result;
    char buffer[1024];
    int up = 0, down = 0, left = 0, right = 0;
    int x, y, dist;

    tcgetattr(STDIN_FILENO, &old_settings);
    new_settings = old_settings;
    new_settings_no_echo = old_settings;

    new_settings.c_lflag &= ~ICANON;
    new_settings.c_cc[VTIME] = 0;
    new_settings.c_cc[VMIN] = 0;

    tcsetattr(STDIN_FILENO, TCSANOW, &new_settings);

    fd = open("/dev/tty", O_RDWR | O_NOCTTY);
    tcgetattr(fd, &new_settings_no_echo);
    new_settings_no_echo.c_lflag &= ~ICANON;
    tcsetattr(fd, TCSANOW, &new_settings_no_echo);

    while (1) {
        read_result = read(joystick_fd, buffer, sizeof(buffer));
        if (read_result < 0) {
            perror("Read error");
            continue;
        }
        if (buffer[0] & KEY_UP) {
            up = 1;
        }
        if (buffer[0] & KEY_DOWN) {
            down = 1;
        }
        if (buffer[0] & KEY_LEFT) {
            left = 1;
        }
        if (buffer[0] & KEY_RIGHT) {
            right = 1;
        }

        if (up || down) {
            x = PI * (down - up) / 2;
            y = 0;
            dist = 1;
        } else if (left || right) {
            x = 0;
            y = PI * (right - left) / 2;
            dist = 1;
        } else {
            x = 0;
            y = 0;
            dist = 0;
        }

        printf("x=%f, y=%f, dist=%d\n", x, y, dist);

        tcsetattr(fd, TCSANOW, &old_settings);
        sleep(1);
    }

    close(fd);
    close(joystick_fd);

    return 0;
}