//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>
#include <sys/select.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <math.h>

#define UP 0
#define DOWN 1
#define LEFT 2
#define RIGHT 3
#define STOP 4

int kbhit(void)
{
    struct timeval tv = { 0L, 0L };
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(0, &fds);
    return select(1, &fds, NULL, NULL, &tv);
}

int getch(void)
{
    int ch;
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void init_car(int *x, int *y, int *direction)
{
    *x = 0;
    *y = 0;
    *direction = STOP;
}

void move_car(int *x, int *y, int direction)
{
    switch (direction) {
    case UP:
        *y -= 1;
        break;
    case DOWN:
        *y += 1;
        break;
    case LEFT:
        *x -= 1;
        break;
    case RIGHT:
        *x += 1;
        break;
    }
}

void draw_car(int x, int y)
{
    printf("\033[2J");
    printf("\033[%d;%dH", y + 1, x + 1);
    printf("[]");
}

int main(void)
{
    int x, y, direction;
    init_car(&x, &y, &direction);

    while (1) {
        if (kbhit()) {
            char key = getch();
            switch (key) {
            case 'w':
                direction = UP;
                break;
            case 's':
                direction = DOWN;
                break;
            case 'a':
                direction = LEFT;
                break;
            case 'd':
                direction = RIGHT;
                break;
            case 'q':
                return 0;
            }
        }

        move_car(&x, &y, direction);
        draw_car(x, y);
        usleep(100000);
    }

    return 0;
}