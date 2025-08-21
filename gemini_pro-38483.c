//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>
#include <sys/ioctl.h>

#define KEY_UP 'w'
#define KEY_DOWN 's'
#define KEY_LEFT 'a'
#define KEY_RIGHT 'd'
#define KEY_QUIT 'q'

struct termios old_tio, new_tio;

void init_terminal() {
    tcgetattr(STDIN_FILENO, &old_tio);
    new_tio = old_tio;
    new_tio.c_lflag &= ~ICANON;
    new_tio.c_lflag &= ~ECHO;
    new_tio.c_cc[VTIME] = 0;
    new_tio.c_cc[VMIN] = 1;
    tcsetattr(STDIN_FILENO, TCSANOW, &new_tio);
}

void restore_terminal() {
    tcsetattr(STDIN_FILENO, TCSANOW, &old_tio);
}

int get_key() {
    int ch;
    ch = getchar();
    if (ch == 27) {
        ch = getchar();
        ch = getchar();
    }
    return ch;
}

void move_car(int key) {
    switch (key) {
        case KEY_UP:
            printf("Moving forward\n");
            break;
        case KEY_DOWN:
            printf("Moving backward\n");
            break;
        case KEY_LEFT:
            printf("Turning left\n");
            break;
        case KEY_RIGHT:
            printf("Turning right\n");
            break;
        case KEY_QUIT:
            exit(0);
            break;
        default:
            printf("Invalid key\n");
            break;
    }
}

int main() {
    init_terminal();
    printf("Remote control car simulation\n");
    printf("Use the arrow keys to control the car\n");
    printf("Press q to quit\n");

    while (1) {
        int key = get_key();
        move_car(key);
    }

    restore_terminal();
    return 0;
}